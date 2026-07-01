// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_stack.h
 * @brief Stack monitoring: canary words, high-water-mark tracking, and fill painting.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Stack-integrity monitoring utilities for detecting stack overflow
 * and measuring worst-case stack usage at runtime.  This header
 * provides operations to:
 *
 *  - write canary (sentinel) words at known stack boundaries;
 *  - validate canary integrity to detect overflow corruption;
 *  - fill (paint) a stack region with a known pattern;
 *  - scan a painted region to find the high-water mark;
 *  - compute the deepest stack penetration in words;
 *  - detect whether stack usage has exceeded a safety threshold.
 *
 * These functions support both top-down and bottom-up stack growth
 * conventions; the caller supplies boundary addresses.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_STACK_H
#define SI32_STACK_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup stack Stack and Memory Region Protection Primitives
 *  @brief CERT C / MISRA C:2012 / CWE-compliant helpers for stack canary
 *         management, guard-region checks, memory-region overlap detection, and
 *         stack high-water-mark estimation.  All functions are pure and reentrant.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *
 *  @see si32_queue.h
 *  @see si32_buffer.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                     | Effect                                | Detection                                | Mitigation                       |
 *  |----------------------------------|---------------------------------------|------------------------------------------|----------------------------------|
 *  | Canary word overwritten          | Stack overflow undetected until check | Periodic canary verification             | Compare against known pattern    |
 *  | High-water-mark under-reported   | Insufficient stack allocation         | Conservative paint-pattern scan          | Report highest unpainted address |
 *  | NULL pointer passed              | No stack check performed              | NULL check at entry                      | Return SI32_ERROR_NULL_POINTER   |
 *  | Paint pattern matches valid data | False high-water reading              | Use unlikely 32-bit pattern (0xDEADBEEF) | Statistical improbability        |
 *  | Pattern or usage value violates domain | Operation rejected              | Domain guard at entry                    | Return SI32_ERROR_DOMAIN         |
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
 *  - Integer width: CHAR_BIT == 8.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */

/* clang-format on */

/**
 * @brief Initialise a stack canary word with a known pattern.
 *
 * Writes @p pattern into *canary_out.  The caller stores this word at the
 * base of a stack frame or guard region and verifies it later with
 * si32_stk_canary_ok_f.
 *
 * @param[in]  pattern    Canary pattern to write (must be non-zero).
 * @param[out] canary_out Pointer to receive the canary word.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STK_001}
 */
si32_error_t si32_stk_canary_init_f(si32_t pattern, si32_t* const canary_out);

/**
 * @brief Verify a stack canary word against the expected pattern.
 *
 * Returns SI32_TRUE when *canary equals @p expected_pattern, indicating the
 * guard region has not been overwritten.
 *
 * @param[in] canary           Pointer to the canary word to verify.
 * @param[in] expected_pattern Pattern written by si32_stk_canary_init_f.
 * @pre canary != SI32_NULL_PTR
 * @return SI32_TRUE if the canary is intact, SI32_FALSE on corruption.
 * @req{STK_002}
 */
SI32_ATTR_PURE si32_bool_t si32_stk_canary_ok_f(const si32_t* const canary, si32_t expected_pattern);

/**
 * @brief Test whether two memory regions overlap in a flat address space.
 *
 * Computes whether [base_a, base_a + size_a) and [base_b, base_b + size_b)
 * share any byte.  All arithmetic is checked to prevent wrap-around.
 *
 * @param[in] base_a Byte offset of the first region.
 * @param[in] size_a Byte size of the first region (must be > 0).
 * @param[in] base_b Byte offset of the second region.
 * @param[in] size_b Byte size of the second region (must be > 0).
 * @return SI32_TRUE if the regions overlap, SI32_FALSE otherwise.
 * @req{STK_003}
 */
SI32_ATTR_CONST si32_bool_t si32_stk_regions_overlap_f(si32_t base_a, si32_t size_a, si32_t base_b, si32_t size_b);

/**
 * @brief Check that a memory region lies strictly inside a container region.
 *
 * Verifies [inner_base, inner_base + inner_size) <=
 * [container_base, container_base + container_size).
 *
 * @param[in] container_base Byte offset of the outer (container) region.
 * @param[in] container_size Byte size of the outer region.
 * @param[in] inner_base     Byte offset of the inner region.
 * @param[in] inner_size     Byte size of the inner region.
 * @return SI32_TRUE if inner is fully contained, SI32_FALSE otherwise.
 * @req{STK_004}
 */
SI32_ATTR_CONST si32_bool_t si32_stk_region_contained_f(si32_t container_base, si32_t container_size, si32_t inner_base,
                                                        si32_t inner_size);

/**
 * @brief Update a stack usage high-water-mark.
 *
 * Sets *hwm to @p current_usage when @p current_usage > *hwm.  Provides a
 * non-allocating way to track worst-case stack depth across a monitoring period.
 *
 * @param[in,out] hwm           Pointer to the high-water-mark accumulator.
 * @param[in]     current_usage Current stack usage (must be >= 0).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STK_005}
 */
si32_error_t si32_stk_hwm_update_f(si32_t* const hwm, si32_t current_usage);

/**
 * @brief Check whether current stack usage exceeds a safety budget.
 *
 * Returns SI32_TRUE when @p current_usage > @p budget, allowing the caller to
 * raise a safety alarm before an overflow occurs.
 *
 * @param[in] current_usage Current stack usage in bytes.
 * @param[in] budget        Maximum allowed stack usage in bytes.
 * @return SI32_TRUE if usage exceeds the budget, SI32_FALSE otherwise.
 * @req{STK_006}
 */
SI32_ATTR_CONST si32_bool_t si32_stk_budget_exceeded_f(si32_t current_usage, si32_t budget);

/**
 * @brief Estimate remaining stack space from a guard-fill count.
 *
 * Given a fill buffer of @p capacity words initialised to @p fill_pattern,
 * counts the number of words still holding @p fill_pattern from the low end
 * and stores the result (in words) in *remaining_words.
 *
 * @param[in]  buf            Pointer to the fill-pattern buffer.
 * @param[in]  capacity       Number of words in the fill buffer (> 0).
 * @param[in]  fill_pattern   Expected intact fill value.
 * @param[out] remaining_words Words still holding the fill pattern.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the buffer capacity.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STK_007}
 */
si32_error_t si32_stk_fill_remaining_f(const si32_t* const buf, si32_t capacity, si32_t fill_pattern,
                                       si32_t* const remaining_words);

/**
 * @brief Validate a frame descriptor: base offset and size both in-range.
 *
 * Checks that @p frame_base >= 0, @p frame_size > 0, and the sum does not
 * overflow, suitable for validating caller-supplied stack-frame descriptors.
 *
 * @param[in] frame_base Byte offset of the frame start.
 * @param[in] frame_size Byte size of the frame.
 * @return SI32_TRUE if the descriptor is valid, SI32_FALSE otherwise.
 * @req{STK_008}
 */
SI32_ATTR_CONST si32_bool_t si32_stk_frame_valid_f(si32_t frame_base, si32_t frame_size);

/**
 * @brief Count consecutive words equal to a guard pattern from the start of a buffer.
 *
 * Scans @p buf from index 0 upward and returns the number of consecutive words
 * that still equal @p guard_pattern.  The scan stops at the first mismatch or
 * at @p length.
 *
 * @param[in]  buf           Pointer to the guard-pattern buffer.
 * @param[in]  length        Number of words to inspect (> 0).
 * @param[in]  guard_pattern Expected intact guard value.
 * @param[out] intact_count  Number of intact guard words.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the length parameter.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{STK_009}
 */
si32_error_t si32_stk_guard_intact_count_f(const si32_t* const buf, si32_t length, si32_t guard_pattern,
                                           si32_t* const intact_count);

/** @} */
#endif /* SI32_STACK_H */
