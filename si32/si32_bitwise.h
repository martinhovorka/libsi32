// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_bitwise.h
 * @brief Bitwise shift, rotate, and logical operations.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Fundamental bitwise logic, shift, and rotate operations with explicit
 * range checking and defined behavior for all input values.  This header
 * provides operations to:
 *
 *  - apply all two-input logic gates: AND, OR, XOR, NAND, NOR, XNOR;
 *  - perform bitwise NOT (complement);
 *  - arithmetic left/right shift with overflow and shift-amount validation;
 *  - circular (barrel) rotate left and right;
 *  - unbounded shift that returns 0 (or sign-extension) for shifts >= 32;
 *  - test whether a value fits in a signed field of N bits;
 *  - saturate or wrap a value to fit in an N-bit signed field;
 *  - extract, set, clear, and toggle individual bits;
 *  - extract and insert contiguous bit fields;
 *  - reverse all 32 bits of a word.
 *
 * Unlike raw C operators, every function avoids undefined behavior for
 * negative operands or out-of-range shift amounts.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_BITWISE_H
#define SI32_BITWISE_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup bitwise Bitwise and Shift Operations
 *  @brief Bitwise logic, shifts, rotations, and bit-width packing.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_bit_operations.h
 *  @see si32_constants.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode               | Effect                          | Detection                          | Mitigation                     |
 *  |----------------------------|---------------------------------|------------------------------------|--------------------------------|
 *  | Rotate amount exceeds 31   | Incorrect rotation result       | Modular reduction of rotate amount | amount & 31u before rotate     |
 *  | Shift of negative value    | Implementation-defined behavior | Unsigned cast before shift         | Always shift unsigned operand  |
 *  | NULL pointer passed        | No result written               | NULL check at entry                | Return SI32_ERROR_NULL_POINTER |
 *  | Bit-width packing overflow | Truncation of packed field      | Width validation before pack       | Return SI32_ERROR_OVERFLOW     |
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
 */
/* clang-format on */

/**
 * @brief Bitwise AND: a & b.
 *
 * Computes the bitwise AND of two 32-bit values. Each result bit is 1 only
 * when both corresponding input bits are 1.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @return a & b.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_and_f(const si32_t a, const si32_t b);

/**
 * @brief Bitwise OR: a | b.
 *
 * Computes the bitwise OR of two 32-bit values. Each result bit is 1 when at
 * least one corresponding input bit is 1.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @return a | b.
 * @req{BW_002}
 */
SI32_ATTR_CONST si32_t si32_bw_or_f(const si32_t a, const si32_t b);

/**
 * @brief Bitwise XOR: a ^ b.
 *
 * Computes the bitwise exclusive-OR of two 32-bit values. Each result bit is 1
 * when the corresponding input bits differ.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @return a ^ b.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_xor_f(const si32_t a, const si32_t b);

/**
 * @brief Bitwise NAND: ~(a & b).
 *
 * Computes ~(a & b), the bitwise negation of the AND result. Each result bit
 * is 0 only when both corresponding input bits are 1.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @return ~(a & b).
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_nand_f(const si32_t a, const si32_t b);

/**
 * @brief Bitwise NOR: ~(a | b).
 *
 * Computes ~(a | b), the bitwise negation of the OR result. Each result bit is
 * 1 only when both corresponding input bits are 0.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @return ~(a | b).
 * @req{BW_003}
 */
SI32_ATTR_CONST si32_t si32_bw_nor_f(const si32_t a, const si32_t b);

/**
 * @brief Bitwise XNOR: ~(a ^ b).
 *
 * Casts both operands to unsigned, computes XOR then bitwise NOT,
 * and converts back to signed representation.
 *
 * @param[in] a First operand.
 * @param[in] b Second operand.
 * @return ~(a ^ b).
 * @req{BW_004}
 */
SI32_ATTR_CONST si32_t si32_bw_xnor_f(const si32_t a, const si32_t b);

/**
 * @brief Bitwise NOT: ~a.
 *
 * Computes the one's complement (bitwise inversion) of the value, flipping
 * every bit from 0 to 1 and vice versa.
 *
 * @param[in] a Operand.
 * @return ~a.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_not_f(const si32_t a);

/**
 * @brief Arithmetic left shift with overflow and range checking.
 *
 * Casts to unsigned, shifts left, and casts back. Returns
 * SI32_ERROR_OUT_OF_RANGE if shift is outside [0, 31].
 *
 * @param[in]  a      Value to shift.
 * @param[in]  shift  Number of positions; if shift < 0 or > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the shifted value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (shift < 0 or > 31).
 * @post On success, *result contains the shifted value.
 * @post On any error return, *result is unchanged.
 * @req{BW_001}
 */
si32_error_t si32_bw_shl_f(const si32_t a, const si32_t shift, si32_t* const result);

/**
 * @brief Arithmetic right shift with range checking (sign-extending).
 *
 * Shifts the value right by the specified number of bit positions with sign
 * extension (arithmetic shift). The sign bit is replicated into vacated
 * high-order positions.
 *
 * @param[in]  a      Value to shift.
 * @param[in]  shift  Number of positions; if shift < 0 or >= 32, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the shifted value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (shift < 0 or >= 32).
 * @post On success, *result contains the sign-extended shifted value.
 * @post On any error return, *result is unchanged.
 * @req{BW_001}
 */
si32_error_t si32_bw_shr_f(const si32_t a, const si32_t shift, si32_t* const result);

/**
 * @brief Circular left rotate of a 32-bit value.
 *
 * Masks the shift amount to 0..31 and performs a bitwise left rotation
 * in unsigned arithmetic: (ua << s) | (ua >> (32 - s)).
 *
 * @param[in] a     Value to rotate.
 * @param[in] shift Number of positions (masked to 0..31).
 * @return Left-rotated value.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_rotl_f(const si32_t a, const si32_t shift);

/**
 * @brief Circular right rotate of a 32-bit value.
 *
 * Masks the shift amount to 0..31 and performs a bitwise right rotation
 * in unsigned arithmetic: (ua >> s) | (ua << (32 - s)).
 *
 * @param[in] a     Value to rotate.
 * @param[in] shift Number of positions (masked to 0..31).
 * @return Right-rotated value.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_rotr_f(const si32_t a, const si32_t shift);

/**
 * @brief Unbounded left shift: returns 0 when shift >= 32 instead of UB.
 *
 * Casts to unsigned, shifts left, and casts back. Returns 0 when
 * shift is negative or >= 32 instead of invoking undefined behaviour.
 *
 * @param[in] a     Value to shift.
 * @param[in] shift Shift amount (any non-negative value).
 * @return Shifted value, or 0 if shift >= 32.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_unbounded_shl_f(const si32_t a, const si32_t shift);

/**
 * @brief Unbounded right shift: returns 0 (or -1 for negative) when shift >= 32.
 *
 * Shifts the value right by the specified number of bit positions with sign
 * extension (arithmetic shift). The sign bit is replicated into vacated
 * high-order positions.
 *
 * @param[in] a     Value to shift.
 * @param[in] shift Shift amount (any non-negative value).
 * @return Shifted value, or 0/-1 (sign-extended) if shift >= 32.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_unbounded_shr_f(const si32_t a, const si32_t shift);

/**
 * @brief Check if a signed value fits in a signed field of @p width bits.
 *
 * Returns SI32_TRUE when value is in [-(1 << (width-1)), (1 << (width-1)) - 1].
 *
 * @param[in] value Value to test.
 * @param[in] width Bit width (1..32); if width is out of range, returns SI32_FALSE.
 * @return SI32_TRUE if value is representable, SI32_FALSE otherwise or if width is out of range.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_bool_t si32_bw_fits_in_bits_f(const si32_t value, const si32_t width);

/**
 * @brief Saturate a value to fit in a signed field of @p width bits.
 *
 * Clamps value to [-(1 << (width-1)), (1 << (width-1)) - 1].
 *
 * @param[in]  value  Value to saturate.
 * @param[in]  width  Bit width (1..31); if width < 1 or > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the saturated value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (width < 1 or > 31).
 * @post On success, *result contains the saturated value.
 * @post On any error return, *result is unchanged.
 * @req{BW_001}
 */
si32_error_t si32_bw_saturate_to_bits_f(const si32_t value, const si32_t width, si32_t* const result);

/**
 * @brief Wrap (truncate) a value to fit in a signed field of @p width bits.
 *
 * Masks to the low width bits and sign-extends from bit (width - 1).
 *
 * @param[in]  value  Value to truncate and sign-extend.
 * @param[in]  width  Bit width (1..31); if width < 1 or > 31, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the wrapped value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE
 *         (width < 1 or > 31).
 * @post On success, *result contains the wrapped value.
 * @post On any error return, *result is unchanged.
 * @req{BW_001}
 */
si32_error_t si32_bw_wrap_to_bits_f(const si32_t value, const si32_t width, si32_t* const result);

/**
 * @brief Extract a single bit from a word.
 *
 * Returns 1 if bit @p pos of @p word is set, 0 otherwise.
 *
 * @param[in] word  Source word.
 * @param[in] pos   Bit position (0 = LSB; must be in [0, 31]).
 * @return 1 if the bit is set, 0 if clear.  Returns 0 if pos is out of range.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_get_bit_f(const si32_t word, const si32_t pos);

/**
 * @brief Return a copy of @p word with bit @p pos forced to 1.
 *
 * @param[in] word  Source word.
 * @param[in] pos   Bit position to set (0-31).  Out-of-range pos is a no-op.
 * @return Word with the specified bit set.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_set_bit_f(const si32_t word, const si32_t pos);

/**
 * @brief Return a copy of @p word with bit @p pos forced to 0.
 *
 * @param[in] word  Source word.
 * @param[in] pos   Bit position to clear (0-31).  Out-of-range pos is a no-op.
 * @return Word with the specified bit cleared.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_clear_bit_f(const si32_t word, const si32_t pos);

/**
 * @brief Return a copy of @p word with bit @p pos toggled.
 *
 * @param[in] word  Source word.
 * @param[in] pos   Bit position to toggle (0-31).  Out-of-range pos is a no-op.
 * @return Word with the specified bit inverted.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_toggle_bit_f(const si32_t word, const si32_t pos);

/**
 * @brief Extract a contiguous bit field.
 *
 * Returns the @p width bits of @p word starting at @p start_pos, right-aligned
 * (i.e. the field occupies bits [start_pos, start_pos+width-1] and the
 * result is shifted so bit start_pos maps to result bit 0).
 *
 * @param[in]  word       Source word.
 * @param[in]  start_pos  LSB position of the field; if start_pos < 0, > 31, or start_pos+width > 32, returns SI32_ERROR_DOMAIN.
 * @param[in]  width      Number of bits to extract (1-32); if width < 1 or > 32, returns SI32_ERROR_DOMAIN.
 * @param[out] result     Pointer to store the extracted field value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (invalid pos or width).
 * @post On success, *result contains the extracted field value.
 * @post On any error return, *result is unchanged.
 * @req{BW_001}
 */
si32_error_t si32_bw_extract_field_f(const si32_t word, const si32_t start_pos, const si32_t width,
                                     si32_t* const result);

/**
 * @brief Insert a value into a contiguous bit field of a word.
 *
 * Clears bits [start_pos, start_pos+width-1] of @p word and ORs in @p field
 * (masked to @p width bits) at that position, returning the modified word.
 *
 * @param[in]  word       Base word to modify.
 * @param[in]  field      Value to insert (only the low @p width bits are used).
 * @param[in]  start_pos  LSB position of the field; if start_pos < 0, > 31, or start_pos+width > 32, returns SI32_ERROR_DOMAIN.
 * @param[in]  width      Number of bits (1-32); if width < 1 or > 32, returns SI32_ERROR_DOMAIN.
 * @param[out] result     Pointer to store the modified word; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains the modified word.
 * @post On any error return, *result is unchanged.
 * @req{BW_001}
 */
si32_error_t si32_bw_insert_field_f(const si32_t word, const si32_t field, const si32_t start_pos, const si32_t width,
                                    si32_t* const result);

/**
 * @brief Reverse all 32 bits of a word.
 *
 * Bit 0 of the result is bit 31 of @p word, bit 1 of the result is bit 30,
 * and so on.  Implemented with a constant-time bit-reversal network.
 *
 * @param[in] word  Source word.
 * @return The bit-reversed word.
 * @req{BW_001}
 */
SI32_ATTR_CONST si32_t si32_bw_reverse_bits_f(const si32_t word);

/** @} */

#endif /* SI32_BITWISE_H */
