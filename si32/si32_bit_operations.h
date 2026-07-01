// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_bit_operations.h
 * @brief Bit counting, field extraction/insertion, scatter/gather, and bit tricks.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Comprehensive bit-level manipulation toolkit covering counting,
 * extraction, insertion, and positional queries on 32-bit integers.
 * This header provides operations to:
 *
 *  - count set/zero bits (popcount), leading/trailing zeros and ones;
 *  - find first/last set or clear bit positions (MSB and LSB variants);
 *  - compute Hamming distance and bit-transition counts;
 *  - get, set, clear, and toggle individual bits;
 *  - extract and insert signed/unsigned bit fields with width validation;
 *  - sign-extend narrow values to full 32 bits;
 *  - scatter and gather bits by mask (software PDEP/PEXT);
 *  - generate contiguous bitmasks and merge bits under mask;
 *  - perform log2 ceiling, bit reversal, and nibble reversal;
 *  - detect zero bytes and target bytes in packed words (SWAR);
 *  - convert between binary and Gray code;
 *  - Morton/Z-order encode and decode pairs of 16-bit coordinates;
 *  - carry-less (polynomial) multiply two 16-bit values.
 *
 * All functions are branchless or bounded-iteration and produce
 * deterministic results suitable for hard-real-time contexts.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_BIT_OPERATIONS_H
#define SI32_BIT_OPERATIONS_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup bit_operations Bit Manipulation, Counting, and Utilities
 *  @brief Bit get/set/clear/toggle, field ops, popcount, reversal, and bit queries.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_bitwise.h
 *  @see si32_bitmap.h
 *  @see si32_multiprecision.h  Multi-limb integer arithmetic: add, subtract, multiply, shift, and compare.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                  | Effect                            | Detection                            | Mitigation                                 |
 *  |-------------------------------|-----------------------------------|--------------------------------------|--------------------------------------------|
 *  | Shift amount exceeds 31       | Undefined behavior per C99        | Shift-amount range check at entry    | Return SI32_ERROR_INVALID_ARGUMENT         |
 *  | Field extraction off-by-one   | Adjacent bit included or excluded | Boundary-value unit tests            | Mask computed from width, not end position |
 *  | NULL pointer passed           | No result written                 | NULL check at entry                  | Return SI32_ERROR_NULL_POINTER             |
 *  | Sign extension on right shift | Unexpected high bits in result    | Unsigned intermediate type for shift | Cast to si32_u32_t before shift            |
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
 *  - CHAR_BIT == 8: required for correct byte-width operations (has_zero_byte, has_byte_value, bswap, nibble_reverse).
 *  - Compiler flags: -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Count the number of set bits (1-bits) in the two's-complement representation.
 *
 * Counts the number of bits equal to 1 in the binary representation of the
 * value. The result is always in [0, 32] and is independent of signedness
 * interpretation.
 *
 * @param[in] a Value to inspect.
 * @return Number of 1-bits (0..32).
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_popcount_f(const si32_t a);

/**
 * @brief Count the number of zero bits (32 - popcount).
 *
 * Returns 32 minus the popcount, giving the number of bits equal to zero.
 * The result is always in [0, 32].
 *
 * @param[in] a Value to inspect.
 * @return Number of 0-bits (0..32).
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_count_zeros_f(const si32_t a);

/**
 * @brief Count consecutive zero bits starting from the most-significant bit.
 *
 * Counts consecutive zero bits beginning at bit 31 and moving toward bit 0.
 * Returns 32 when the input is zero. Equivalent to __builtin_clz for non-zero
 * values.
 *
 * @param[in] a Value to inspect.
 * @return Number of leading zeros (0..32). Returns 32 for a == 0.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_leading_zeros_f(const si32_t a);

/**
 * @brief Count consecutive one bits starting from the most-significant bit.
 *
 * Counts consecutive one bits beginning at bit 31 and moving toward bit 0.
 * Returns 32 when all bits are set (input == -1).
 *
 * @param[in] a Value to inspect.
 * @return Number of leading ones (0..32). Returns 32 for a == -1.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_leading_ones_f(const si32_t a);

/**
 * @brief Count leading redundant sign bits (leading bits identical to the sign bit, minus 1).
 *
 * Computes leading_zeros(a XOR (a << 1)) - 1 to count sign-bit
 * transitions.
 *
 * @param[in] a Value to inspect.
 * @return Number of redundant sign bits (0..31). Equivalent to __builtin_clrsb.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_clrsb_f(const si32_t a);

/**
 * @brief Count consecutive zero bits starting from the least-significant bit.
 *
 * Isolates the lowest set bit via v & (~v + 1), then counts bits
 * via popcount(isolated - 1).
 *
 * @param[in] a Value to inspect.
 * @return Number of trailing zeros (0..32). Returns 32 for a == 0.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_ctz_f(const si32_t a);

/**
 * @brief Count consecutive one bits starting from the least-significant bit.
 *
 * Inverts input and delegates to ctz: counts trailing zeros of ~a.
 *
 * @param[in] a Value to inspect.
 * @return Number of trailing ones (0..32). Returns 32 for a == -1.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_trailing_ones_f(const si32_t a);

/**
 * @brief Find the 1-based position of the first zero bit from the MSB.
 *
 * Counts leading zeros in ~a; returns leading_zeros(~a) + 1, or 0
 * if a == -1 (no zero bit exists).
 *
 * @param[in] a Value to inspect.
 * @return 1-based bit position (1..32), or 0 if no zero bit exists (a == -1).
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_first_leading_zero_f(const si32_t a);

/**
 * @brief Find the 1-based position of the first one bit from the MSB.
 *
 * Counts leading zeros in a; returns leading_zeros(a) + 1, or 0
 * if a == 0 (no one bit exists).
 *
 * @param[in] a Value to inspect.
 * @return 1-based bit position (1..32), or 0 if no one bit exists (a == 0).
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_first_leading_one_f(const si32_t a);

/**
 * @brief Find the 1-based position of the first zero bit from the LSB.
 *
 * Counts trailing zeros in ~a; returns ctz(~a) + 1, or 0
 * if a == -1 (no zero bit exists).
 *
 * @param[in] a Value to inspect.
 * @return 1-based bit position (1..32), or 0 if no zero bit exists (a == -1).
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_first_trailing_zero_f(const si32_t a);

/**
 * @brief Find the 1-based position of the first one bit from the LSB.
 *
 * Counts trailing zeros in a; returns ctz(a) + 1, or 0
 * if a == 0 (no one bit exists).
 *
 * @param[in] a Value to inspect.
 * @return 1-based bit position (1..32), or 0 if no one bit exists (a == 0).
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_first_trailing_one_f(const si32_t a);

/**
 * @brief Hamming distance: number of differing bits between a and b.
 *
 * XORs inputs and counts set bits: popcount(a ^ b).
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @return popcount(a ^ b).
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_hamming_distance_f(const si32_t a, const si32_t b);

/**
 * @brief Count the number of 0-to-1 and 1-to-0 transitions in the bit pattern.
 *
 * Counts set bits in a XOR (a >> 1); each transition produces one bit.
 *
 * @param[in] a Value to inspect.
 * @return Number of bit transitions (0..31).
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bit_transitions_f(const si32_t a);

/**
 * @brief Get the value of a single bit at position @p pos.
 *
 * Extracts bit at pos via right-shift and mask.
 *
 * @param[in]  a      Value to inspect.
 * @param[in]  pos    Bit position (0 = LSB, 31 = MSB); if pos < 0 or pos > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store SI32_BIT_LOW or SI32_BIT_HIGH; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (pos < 0 or pos > 31).
 * @post On success, *result contains SI32_BIT_LOW or SI32_BIT_HIGH.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_get_f(const si32_t a, const si32_t pos, si32_bit_t* const result);

/**
 * @brief Return a with bit at position @p pos set to 1.
 *
 * ORs a with (1 << pos).
 *
 * @param[in]  a      Original value.
 * @param[in]  pos    Bit position (0..31); if pos < 0 or pos > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the modified value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (pos < 0 or pos > 31).
 * @post On success, *result contains the value with the specified bit set.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_002}
 */
si32_error_t si32_bit_bit_set_f(const si32_t a, const si32_t pos, si32_t* const result);

/**
 * @brief Return a with bit at position @p pos cleared to 0.
 *
 * ANDs a with ~(1 << pos).
 *
 * @param[in]  a      Original value.
 * @param[in]  pos    Bit position (0..31); if pos < 0 or pos > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the modified value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (pos < 0 or pos > 31).
 * @post On success, *result contains the value with the specified bit cleared.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_003}
 */
si32_error_t si32_bit_bit_clear_f(const si32_t a, const si32_t pos, si32_t* const result);

/**
 * @brief Return a with bit at position @p pos toggled.
 *
 * XORs a with (1 << pos).
 *
 * @param[in]  a      Original value.
 * @param[in]  pos    Bit position (0..31); if pos < 0 or pos > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the modified value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (pos < 0 or pos > 31).
 * @post On success, *result contains the value with the specified bit toggled.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_004}
 */
si32_error_t si32_bit_bit_toggle_f(const si32_t a, const si32_t pos, si32_t* const result);

/**
 * @brief Extract an unsigned bit field of @p width bits starting at @p pos.
 *
 * Right-shifts by pos and masks to width bits (zero-extended).
 *
 * @param[in]  a      Source value.
 * @param[in]  pos    Starting bit position (LSB of the field); if pos < 0 or pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  width  Width in bits (1..32, pos + width <= 32); if width < 1 or pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the zero-extended field value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the zero-extended field value.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_field_get_f(const si32_t a, const si32_t pos, const si32_t width, si32_t* const result);

/**
 * @brief Extract a signed bit field of @p width bits starting at @p pos (sign-extended).
 *
 * Extracts width bits and replicates the top bit through bits [width, 31]
 * to produce a sign-extended 32-bit value.
 *
 * @param[in]  a      Source value.
 * @param[in]  pos    Starting bit position (LSB of the field); if pos < 0 or pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  width  Width in bits (1..32, pos + width <= 32); if width < 1 or pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the sign-extended field value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the sign-extended field value.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_field_get_signed_f(const si32_t a, const si32_t pos, const si32_t width,
                                             si32_t* const result);

/**
 * @brief Insert an unsigned value into a bit field of @p width bits at @p pos.
 *
 * Clears the target field in a, then ORs the low width bits of value
 * shifted to pos.
 *
 * @param[in]  a      Original value.
 * @param[in]  pos    Starting bit position; if pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  width  Width in bits (1..32, pos + width <= 32); if pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  value  Value to insert (only the low @p width bits are used).
 * @param[out] result Pointer to store the modified value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the value with the field updated.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_field_set_f(const si32_t a, const si32_t pos, const si32_t width, const si32_t value,
                                      si32_t* const result);

/**
 * @brief Insert a signed value into a bit field of @p width bits at @p pos with width validation.
 *
 * Validates that value fits in a signed field of width bits, then clears
 * the target field and ORs the truncated value into position.
 *
 * @param[in]  a      Original value.
 * @param[in]  pos    Starting bit position; if pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  width  Width in bits (1..32, pos + width <= 32); if pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  value  Signed value to insert; if value does not fit in @p width signed bits, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result Pointer to store the modified value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_INVALID_ARGUMENT (value doesn't fit).
 * @post On success, *result contains the value with the signed field updated.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_field_set_signed_f(const si32_t a, const si32_t pos, const si32_t width, const si32_t value,
                                             si32_t* const result);

/**
 * @brief Sign-extend a @p width-bit value to full 32 bits.
 *
 * Replicates bit (width-1) through bits [width, 31].
 *
 * @param[in]  value  Value whose low @p width bits are sign-extended.
 * @param[in]  width  Original bit width (1..32); if width < 1 or width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the sign-extended value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (width < 1 or > 32).
 * @post On success, *result contains the sign-extended value.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_sign_extend_f(const si32_t value, const si32_t width, si32_t* const result);

/**
 * @brief Scatter bits of value to positions indicated by mask (software PDEP).
 *
 * Iterates over 32 bit positions; for each set bit in mask, deposits
 * the next source bit from value.
 *
 * @param[in] value Source bits (consumed from LSB upward).
 * @param[in] mask  Bit positions to deposit into.
 * @return Deposited value.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bit_deposit_f(const si32_t value, const si32_t mask);

/**
 * @brief Gather bits of value at positions indicated by mask (software PEXT).
 *
 * Iterates over 32 positions; for each set bit in mask, extracts the
 * source bit and packs it into the LSBs of the result.
 *
 * @param[in] value Source value.
 * @param[in] mask  Bit positions to extract from.
 * @return Extracted bits packed into LSB.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bit_extract_f(const si32_t value, const si32_t mask);

/**
 * @brief Generate a contiguous bitmask of width bits starting at pos.
 *
 * Returns ((1 << width) - 1) << pos.
 *
 * @param[in]  pos    Starting bit position (0..31); if pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  width  Width in bits (1..32, pos + width <= 32); if pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the mask; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the generated bitmask.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_mask_f(const si32_t pos, const si32_t width, si32_t* const result);

/**
 * @brief Merge bits under mask: (a & ~mask) | (b & mask).
 *
 * Computes bitwise blend: takes bits from a where mask is 0, and
 * bits from b where mask is 1.
 *
 * @param[in] a    Background value.
 * @param[in] b    Foreground value.
 * @param[in] mask Selection mask (1 = take from b, 0 = take from a).
 * @return Blended result.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bit_blend_f(const si32_t a, const si32_t b, const si32_t mask);

/**
 * @brief Isolate the lowest set bit: a & (-a).
 *
 * Computes a & (~a + 1) using unsigned arithmetic to isolate the
 * least-significant set bit.
 *
 * @param[in] a Value to inspect.
 * @return Isolated lowest set bit, or 0 if a == 0.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bit_isolate_lowest_f(const si32_t a);

/**
 * @brief Clear the lowest set bit: a & (a - 1).
 *
 * Subtracts 1 (which flips the lowest set bit and all trailing zeros)
 * and ANDs to clear the lowest set bit.
 *
 * @param[in] a Value to modify.
 * @return Value with lowest set bit cleared.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bit_clear_lowest_f(const si32_t a);

/**
 * @brief Set the lowest clear bit: a | (a + 1).
 *
 * Adds 1 (which sets the lowest clear bit) then ORs to set that
 * zero bit in the result.
 *
 * @param[in] a Value to modify.
 * @return Value with lowest clear bit set.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bit_set_lowest_clear_f(const si32_t a);

/**
 * @brief Fill all bits below the lowest set bit: a | (a - 1).
 *
 * Subtracts 1 (flipping the lowest set bit and clearing trailing zeros)
 * then ORs to propagate the lowest set bit downward.
 *
 * @param[in] a Value to modify.
 * @return Value with bits propagated below lowest set bit.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bit_propagate_lowest_f(const si32_t a);

/**
 * @brief Ceiling of log2(a) using bit operations.
 *
 * Returns 32 - clz(a - 1) for a > 1, 0 for a == 1.
 *
 * @param[in]  a      Positive operand; if a <= 0, returns SI32_ERROR_DOMAIN.
 * @param[out] result Pointer to store ceil(log2(a)); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (a <= 0).
 * @post On success, *result contains ceil(log2(a)).
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_ceil_log2_f(const si32_t a, si32_t* const result);

/**
 * @brief Reverse the order of 8 nibbles in a 32-bit value.
 *
 * Reverses the order of the eight 4-bit nibbles within the 32-bit word. This
 * differs from full bit-reversal in that bits within each nibble retain their
 * relative order.
 *
 * @param[in] a Value to reverse.
 * @return Nibble-reversed value.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_nibble_reverse_f(const si32_t a);

/**
 * @brief Tile a width-bit pattern across all 32 bits.
 *
 * Replicates a narrow bit pattern across the full 32-bit word by shifting and
 * OR-ing until all bit positions are filled. Returns 0 for invalid width
 * values.
 *
 * @param[in] pattern Bit pattern (low width bits used).
 * @param[in] width   Pattern width (1..32).
 * @return Replicated pattern, or 0 if width is invalid.
 * @attention The 0 sentinel is the sole error indicator for invalid width; callers MUST verify width is in [1, 32] before using the return value.
 * @note Complexity: O(32 / width) where width is in [1, 32].
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bit_replicate_f(const si32_t pattern, const si32_t width);

/**
 * @brief Check if any byte in the 32-bit word is zero (SWAR technique).
 *
 * Uses the bit trick ((a - 0x01010101) & ~a & 0x80808080) != 0
 * to detect a zero byte without branching.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE if any byte is zero, SI32_FALSE otherwise.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_bool_t si32_bit_has_zero_byte_f(const si32_t a);

/**
 * @brief Check if any byte in the 32-bit word equals the given byte value.
 *
 * XORs a with byte replicated to all four lanes, then applies
 * the has_zero_byte SWAR test.
 *
 * @param[in] a    Value to search.
 * @param[in] byte Byte value to find (0..255).
 * @return SI32_TRUE if any byte matches, SI32_FALSE otherwise.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_bool_t si32_bit_has_byte_value_f(const si32_t a, const si32_u8_t byte);

/**
 * @brief Bitwise majority of three values: (a & b) | (b & c) | (a & c).
 *
 * Computes three-way bitwise majority: a bit is 1 if two or more
 * inputs have 1 in that position.
 *
 * @param[in] a First value.
 * @param[in] b Second value.
 * @param[in] c Third value.
 * @return Bitwise majority result.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_majority3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief Popcount of bits in positions [lo, hi] inclusive.
 *
 * Masks off bits outside the range [lo, hi], then counts the
 * remaining set bits. Returns -1 if lo > hi or either position
 * is outside [0, 31].
 *
 * @param[in] a  Value to inspect.
 * @param[in] lo Lower bit position (0..31).
 * @param[in] hi Upper bit position (lo..31).
 * @return Number of set bits in the specified range, or -1 if range is invalid.
 * @attention The -1 sentinel is the sole error indicator; callers MUST check for -1 before using the return value as a popcount.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bit_count_in_range_f(const si32_t a, const si32_t lo, const si32_t hi);

/**
 * @brief Find the next set bit at or after position pos.
 *
 * Masks off bits below pos and returns the position of the lowest
 * remaining set bit.
 *
 * @param[in]  a      Value to search.
 * @param[in]  pos    Starting bit position (0..31); if pos < 0 or pos > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the position of the found bit; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_NOT_FOUND.
 * @note Complexity: O(32 - pos) worst case.
 * @post On success, *result contains the 0-based position of the next set bit.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_next_set_bit_f(const si32_t a, const si32_t pos, si32_t* const result);

/**
 * @brief Find the last set bit at or before position pos.
 *
 * Masks off bits above pos and returns the position of the highest
 * remaining set bit.
 *
 * @param[in]  a      Value to search.
 * @param[in]  pos    Starting bit position (0..31); if pos < 0 or pos > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the position of the found bit; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_NOT_FOUND.
 * @note Complexity: O(pos + 1) worst case.
 * @post On success, *result contains the 0-based position of the previous set bit.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_prev_set_bit_f(const si32_t a, const si32_t pos, si32_t* const result);

/**
 * @brief Swap two individual bits at positions pos1 and pos2.
 *
 * If the bits at pos1 and pos2 differ, XORs both positions to swap them.
 *
 * @param[in]  a    Original value.
 * @param[in]  pos1 First bit position (0..31); if pos1 < 0 or pos1 > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  pos2 Second bit position (0..31); if pos2 < 0 or pos2 > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the modified value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the value with the two bits swapped.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_swap_f(const si32_t a, const si32_t pos1, const si32_t pos2, si32_t* const result);

/**
 * @brief Toggle a contiguous bit field of width bits starting at pos.
 *
 * XORs a with a width-bit mask shifted to pos.
 *
 * @param[in]  a      Original value.
 * @param[in]  pos    Starting bit position; if pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  width  Width in bits (1..32, pos + width <= 32); if pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the modified value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the value with the field toggled.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_field_toggle_f(const si32_t a, const si32_t pos, const si32_t width, si32_t* const result);

/**
 * @brief Clear a contiguous bit field of width bits starting at pos.
 *
 * ANDs a with the complement of a width-bit mask shifted to pos.
 *
 * @param[in]  a      Original value.
 * @param[in]  pos    Starting bit position; if pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  width  Width in bits (1..32, pos + width <= 32); if pos + width > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the modified value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the value with the field cleared.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_field_clear_f(const si32_t a, const si32_t pos, const si32_t width, si32_t* const result);

/**
 * @brief Deposit bits at explicit positions given by an array.
 *
 * Takes the low n bits from value and places each at the
 * corresponding position in the result.
 *
 * @param[in]  value     Source bits (consumed from LSB upward).
 * @param[in]  positions Array of bit positions to deposit into (each 0..31); if any position < 0 or > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  n         Number of positions (0..32); if n < 0 or n > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result    Pointer to store the deposited value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(n) where n is the number of positions.
 * @post On success, *result contains the deposited value.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_pdep_mask_f(const si32_t value, const si32_t* const positions, const si32_t n,
                                  si32_t* const result);

/**
 * @brief Reverse the order of all 32 bits.
 *
 * Reverses the order of all 32 bits in the value so that the MSB becomes the
 * LSB and vice versa. Useful for FFT bit-reversal permutations and certain
 * serial protocols.
 *
 * @param[in] a Value to reverse.
 * @return Bit-reversed value.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bitreverse_f(const si32_t a);

/**
 * @brief Compute the parity (popcount mod 2) of the value.
 *
 * Returns 1 if the number of set bits is odd, 0 if even.
 * Computed by folding the popcount result with bitwise AND 1.
 *
 * @param[in] a Value to inspect.
 * @return 0 if even number of set bits, 1 if odd.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_parity_f(const si32_t a);

/**
 * @brief Reverse the byte order (endian swap) of a 32-bit value.
 *
 * Swaps bytes 0<->3 and 1<->2 via shift-and-mask, converting
 * between big-endian and little-endian representations.
 *
 * @param[in] a Value to byte-swap.
 * @return Byte-swapped value.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_bswap_f(const si32_t a);

/**
 * @brief Check if a value is a positive power of two.
 *
 * Tests whether the value has exactly one bit set using bitwise arithmetic.
 * Returns true only for positive values that are exact powers of two (1, 2,
 * 4, 8, ...).
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE if a > 0 and a is a power of 2, SI32_FALSE otherwise.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_bool_t si32_bit_is_power_of_two_f(const si32_t a);

/**
 * @brief Smallest power of 2 greater than or equal to a (bit ceiling).
 *
 * Rounds the input up to the nearest power of two by finding the highest set
 * bit and propagating it downward. Returns an error if the result would
 * exceed the representable signed 32-bit range.
 *
 * @param[in]  a      Positive input value; if a <= 0, returns SI32_ERROR_DOMAIN.
 * @param[out] result Pointer to store the result; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (a <= 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the smallest power of two >= a.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_next_power_of_two_f(const si32_t a, si32_t* const result);

/**
 * @brief Largest power of 2 less than or equal to a (bit floor).
 *
 * Rounds the input down to the nearest power of two by isolating the highest
 * set bit position. The input must be positive.
 *
 * @param[in]  a      Positive input value; if a <= 0, returns SI32_ERROR_DOMAIN.
 * @param[out] result Pointer to store the result; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (a <= 0).
 * @post On success, *result contains the largest power of two <= a.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_floor_f(const si32_t a, si32_t* const result);

/**
 * @brief Minimum number of bits needed to represent a (floor(log2(a)) + 1).
 *
 * Computes ceil(log2(n)), which gives the minimum number of bits required to
 * encode n distinct values in a binary representation.
 *
 * @param[in]  a      Positive input value; if a <= 0, returns SI32_ERROR_DOMAIN.
 * @param[out] result Pointer to store the bit width; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (a <= 0).
 * @post On success, *result contains the minimum number of bits to represent a.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_width_f(const si32_t a, si32_t* const result);

/**
 * @brief Binary to Gray code conversion.
 *
 * Computes a XOR (a >> 1) to convert binary to reflected Gray code.
 *
 * @param[in] a Binary value.
 * @return Gray-coded value.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_gray_encode_f(const si32_t a);

/**
 * @brief Gray code to binary conversion.
 *
 * Iteratively XORs shifted masks: starts with g, then XORs with
 * mask >>= 1 repeatedly until mask == 0.
 *
 * @param[in] a Gray-coded value.
 * @return Binary value.
 * @note Complexity: O(log a) where a is the number of significant bits in the input.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_gray_decode_f(const si32_t a);

/**
 * @brief Morton/Z-order encode: interleave bits of two 16-bit values.
 *
 * Interleaves the low 16 bits of x and y into a single 32-bit
 * Morton/Z-order code.
 *
 * @param[in]  x      First 16-bit value (0..65535); if x < 0 or x > 65535, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  y      Second 16-bit value (0..65535); if y < 0 or y > 65535, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the interleaved value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the Morton/Z-order interleaved value.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_interleave_bits_f(const si32_t x, const si32_t y, si32_t* const result);

/**
 * @brief Morton/Z-order decode: deinterleave bits into two 16-bit values.
 *
 * Separates interleaved Morton/Z-order code z back into its
 * x and y components.
 *
 * @param[in]  z  Interleaved value.
 * @param[out] x  Pointer to store the first 16-bit value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[out] y  Pointer to store the second 16-bit value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR.
 * @post On success, *x and *y contain the deinterleaved values.
 * @post On any error return, *x and *y are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_deinterleave_bits_f(const si32_t z, si32_t* const x, si32_t* const y);

/**
 * @brief Carry-less (polynomial) multiply of two 16-bit values into a 32-bit result.
 *
 * For each set bit in the second operand, XORs the first operand
 * shifted by that bit position into the result.
 *
 * @param[in] a First operand (low 16 bits used).
 * @param[in] b Second operand (low 16 bits used).
 * @return Carry-less product.
 * @req{BIT_001}
 */
SI32_ATTR_CONST si32_t si32_bit_clmul16_f(const si32_t a, const si32_t b);

/**
 * @brief Deposit bits at positions given by an array (inverse of pdep_mask).
 *
 * Places the low n bits of value at the explicit bit positions
 * specified by the array.
 *
 * @param[in]  value     Source value whose low n bits are deposited.
 * @param[in]  positions Array of bit positions; if any position < 0 or > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  n         Number of positions (0..32); if n < 0 or n > 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result    Pointer to store the result; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(n) where n is the number of positions.
 * @post On success, *result contains the scattered value.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_scatter_f(const si32_t value, const si32_t* const positions, const si32_t n,
                                    si32_t* const result);

/**
 * @brief Reverse the lowest n bits of a value.
 *
 * Extracts the lowest n bits, reverses their order, and clears
 * bits above position n-1. Bits outside the reversed range are
 * zeroed.
 *
 * @param[in]  a      Input value.
 * @param[in]  n      Number of bits to reverse (1-32); if n < 1 or n > 32, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result Pointer to store the result; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the value with the lowest n bits reversed.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_reverse_n_f(const si32_t a, const si32_t n, si32_t* const result);

/**
 * @brief 0-based position of the lowest set bit.
 *
 * Returns ctz(a), the count of trailing zeros.
 *
 * @param[in]  a      Input value; if a == 0, returns SI32_ERROR_DOMAIN.
 * @param[out] result Pointer to store the bit position; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (a == 0).
 * @post On success, *result contains the 0-based position of the lowest set bit.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_lowest_set_bit_pos_f(const si32_t a, si32_t* const result);

/**
 * @brief 0-based position of the highest set bit.
 *
 * Returns 31 - clz(a).
 *
 * @param[in]  a      Input value; if a == 0, returns SI32_ERROR_DOMAIN.
 * @param[out] result Pointer to store the bit position; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (a == 0).
 * @post On success, *result contains the 0-based position of the highest set bit.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_highest_set_bit_pos_f(const si32_t a, si32_t* const result);

/**
 * @brief Length of contiguous run of same-value bits starting at position pos.
 *
 * Counts consecutive bits equal to the bit at pos, scanning toward
 * the MSB.
 *
 * @param[in]  a      Input value.
 * @param[in]  pos    Starting bit position (0-31); if pos < 0 or pos > 31, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result Pointer to store the run length; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @note Complexity: O(32 - pos) worst case.
 * @post On success, *result contains the run length.
 * @post On any error return, all output pointer parameters are unchanged.
 * @req{BIT_001}
 */
si32_error_t si32_bit_bit_run_length_f(const si32_t a, const si32_t pos, si32_t* const result);

/** @} */

#endif /* SI32_BIT_OPERATIONS_H */
