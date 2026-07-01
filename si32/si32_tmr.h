// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_tmr.h
 * @brief Triple Modular Redundancy (TMR) bit-level encoding, decoding, scrubbing, and SEU detection.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Radiation-hardened storage patterns for space-grade and high-
 * reliability applications.  This header provides operations to:
 *
 *  - encode logical bits and nibbles into triplicated form within a
 *    32-bit word;
 *  - decode via majority vote, correcting any single-bit upset;
 *  - scrub (re-vote and re-write) triplicated storage;
 *  - detect uncorrectable multi-bit upsets;
 *  - compute bit-error counts across triplicated words.
 *
 * Designed for NASA Class A, ESA Cat A, and JAXA Cat I missions where
 * single-event upsets (SEU) in RAM must be transparently corrected.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_TMR_H
#define SI32_TMR_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup tmr Triple Modular Redundancy -- Bit-Level Encoding
 *  @brief Bit-packed TMR encoding, decoding, scrubbing, and SEU detection
 *         for space applications (NASA Class A, ESA Cat A, JAXA Cat I) that
 *         require radiation-hardened single-value storage.
 *
 *  A single bit or nibble is stored in three copies spread across the word
 *  so that any one-bit Single-Event Upset (SEU) can be corrected by a
 *  majority vote.
 *
 *  @par Bit encoding layout
 *  One TMR bit is stored at positions 0, 1, and 2 of a 32-bit word.
 *  All other bit positions are reserved (set to 0 by encode, ignored by decode).
 *
 *  @par Nibble encoding layout
 *  A 4-bit nibble is stored at bit positions [3:0], [7:4], and [11:8]
 *  of a 32-bit word so that an SEU on any single bit of the word corrupts at
 *  most one of the three copies.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_redundancy.h
 *  @see si32_protected.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                             | Effect                            | Detection                     | Mitigation                     |
 *  |------------------------------------------|-----------------------------------|-------------------------------|--------------------------------|
 *  | Single-bit SEU in encoded word           | One of three copies corrupted     | Majority vote corrects        | si32_tmr_scrub_bit_f restores  |
 *  | Double-bit SEU in same copy pair         | Majority vote yields wrong result | Parity or CRC at higher layer | Application-level redundancy   |
 *  | NULL pointer passed                      | No decode performed               | NULL check at entry           | Return SI32_ERROR_NULL_POINTER |
 *  | Invalid encoded word (all copies differ) | No majority exists                | Vote disagreement detected    | Return SI32_TRUE via has_disagreement_f / nibble_disagreement_f |
 *  | Input value out of range                 | No TMR word produced              | Range check at entry          | Return SI32_ERROR_OUT_OF_RANGE                                  |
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

/** @brief Mask selecting the three TMR bit positions (bits 0, 1, 2). */
#define SI32_TMR_BIT_MASK (0x00000007)

/** @brief Mask selecting the three TMR nibble copy positions ([3:0],[7:4],[11:8]). */
#define SI32_TMR_NIBBLE_MASK (0x00000FFF)

/* --- Bit-level TMR ------------------------------------------------------- */

/**
 * @brief Decode a TMR bit word by majority vote.
 *
 * Reads the three bit copies at positions 0, 1, and 2 and returns
 * the majority value.  A single-bit SEU in any copy is corrected.
 *
 * @param[in] word TMR-encoded word.
 * @return SI32_BIT_HIGH if at least two of the three copies are 1,
 *         SI32_BIT_LOW otherwise.
 * @req{TMR_001}
 */
SI32_ATTR_CONST si32_bit_t si32_tmr_decode_bit_f(const si32_t word);

/* --- Nibble-level TMR ---------------------------------------------------- */

/**
 * @brief Encode a 4-bit nibble into a bit-packed TMR word.
 *
 * Places three copies of @p nibble into bit positions [3:0], [7:4],
 * and [11:8].  Returns SI32_ERROR_OUT_OF_RANGE if nibble < 0 or > 15.
 *
 * @param[in]  nibble 4-bit value to encode (0..15).
 * @param[out] result Pointer to store the TMR-encoded word.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TMR_002}
 */
si32_error_t si32_tmr_encode_nibble_f(const si32_t nibble, si32_t* const result);

/**
 * @brief Decode a TMR nibble word by bit-wise majority vote.
 *
 * For each of the four bit positions within the nibble, the majority of the
 * three copies determines the output bit.  Corrects any one-bit SEU in the
 * 12-bit nibble region.
 *
 * @param[in]  word   TMR-encoded word.
 * @param[out] result Pointer to store the decoded nibble (0..15).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TMR_003}
 */
si32_error_t si32_tmr_decode_nibble_f(const si32_t word, si32_t* const result);

/* --- Scrubbing and fault detection --------------------------------------- */

/**
 * @brief Scrub a TMR word by rewriting it from the majority-vote result.
 *
 * Decodes @p word by majority vote and then re-encodes the voted value,
 * producing a clean word with all three copies consistent.  Used in periodic
 * memory scrubbing routines to prevent accumulated SEU bit-flip errors.
 *
 * For bit TMR: decodes as si32_tmr_decode_bit_f(), re-encodes as si32_tmr_encode_bit_f().
 * For nibble TMR: decodes as si32_tmr_decode_nibble_f(), re-encodes as si32_tmr_encode_nibble_f().
 *
 * @param[in]  word       TMR word to scrub (bit TMR format).
 * @param[out] result     Pointer to store the scrubbed (consistent) word.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TMR_004}
 */
si32_error_t si32_tmr_scrub_bit_f(const si32_t word, si32_t* const result);

/**
 * @brief Scrub a TMR nibble word by rewriting it from the majority-vote result.
 *
 * Decodes the nibble by majority vote via @ref si32_tmr_decode_nibble_f(),
 * then re-encodes the voted value via @ref si32_tmr_encode_nibble_f().
 * The resulting word has all three copies consistent with the voted nibble.
 *
 * @param[in]  word   TMR nibble word to scrub.
 * @param[out] result Pointer to store the scrubbed word.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TMR_005}
 */
si32_error_t si32_tmr_scrub_nibble_f(const si32_t word, si32_t* const result);

/**
 * @brief Detect whether any copy disagreement exists in a TMR word.
 *
 * Iterates over all 10 groups of 3 consecutive bits within the low 30 bits
 * of @p word (bit groups [0:2], [3:5], ..., [27:29]).  Returns @c SI32_TRUE
 * if any group contains a bit that differs from the other two copies.
 *
 * @param[in] word TMR-encoded word (bit or multi-bit).
 * @return SI32_TRUE if there is at least one disagreement between copies, SI32_FALSE otherwise.
 * @req{TMR_006}
 */
SI32_ATTR_CONST si32_bool_t si32_tmr_has_disagreement_f(const si32_t word);

/**
 * @brief Detect whether any copy disagreement exists in a TMR nibble word.
 *
 * Extends si32_tmr_has_disagreement_f() to the nibble encoding.  Checks
 * all four bit positions across the three copies stored in
 * [3:0], [7:4], and [11:8] and returns SI32_TRUE if any bit across any
 * pair of copies disagrees.
 *
 * @param[in] word TMR-encoded nibble word.
 * @return SI32_TRUE if at least one bit copy disagrees with another, SI32_FALSE otherwise.
 * @req{TMR_007}
 */
SI32_ATTR_CONST si32_bool_t si32_tmr_nibble_disagreement_f(const si32_t word);

/**
 * @brief Compare two TMR bit words for majority-voted equality.
 *
 * Decodes both words by majority vote and returns SI32_TRUE if the voted
 * values are equal.
 *
 * @param[in] word_a First TMR-encoded bit word.
 * @param[in] word_b Second TMR-encoded bit word.
 * @return SI32_TRUE if both words vote to the same bit value, SI32_FALSE otherwise.
 * @req{TMR_008}
 */
SI32_ATTR_CONST si32_bool_t si32_tmr_compare_bits_f(const si32_t word_a, const si32_t word_b);

/**
 * @brief Encode an 8-bit byte as two TMR nibble words.
 *
 * Splits @p byte into low nibble (bits [3:0]) and high nibble (bits [7:4]),
 * then encodes each as a TMR nibble word using si32_tmr_encode_nibble_f().
 *
 * @param[in]  byte       Byte value to encode (0-255).
 * @param[out] lo_result  Pointer to store the TMR word for the low nibble.
 * @param[out] hi_result  Pointer to store the TMR word for the high nibble.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER,
 *         or SI32_ERROR_OUT_OF_RANGE (byte < 0 or byte > 255).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TMR_009}
 */
si32_error_t si32_tmr_encode_byte_f(const si32_t byte, si32_t* const lo_result, si32_t* const hi_result);

/**
 * @brief Decode an 8-bit byte from two TMR nibble words.
 *
 * Applies majority-vote decoding to @p lo_word and @p hi_word and reassembles
 * the original byte: result = low_nibble | (high_nibble << 4).
 *
 * @param[in]  lo_word  TMR nibble word encoding the low nibble.
 * @param[in]  hi_word  TMR nibble word encoding the high nibble.
 * @param[out] result   Pointer to store the decoded 8-bit byte.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TMR_010}
 */
si32_error_t si32_tmr_decode_byte_f(const si32_t lo_word, const si32_t hi_word, si32_t* const result);

/**
 * @brief Count the number of disagreeing bit positions in a TMR bit word.
 *
 * For a bit TMR word: iterates over 10 groups of 3 consecutive bits and
 * counts how many groups contain a disagreement.  Returns 0 (clean) to
 * 10 (multiple upsets).
 *
 * @param[in] word TMR-encoded bit word.
 * @return Number of 3-bit groups with a disagreement (0..10).
 * @req{TMR_011}
 */
SI32_ATTR_CONST si32_t si32_tmr_upset_count_f(const si32_t word);

/**
 * @brief Encode a single bit value into a bit-packed TMR word.
 *
 * Sets bits 0, 1, and 2 to @p bit; all other bits are 0.
 *
 * @param[in] bit SI32_BIT_HIGH (1) or SI32_BIT_LOW (0).
 * @return TMR-encoded word with the bit replicated at three positions.
 * @req{TMR_012}
 */
SI32_ATTR_CONST si32_t si32_tmr_encode_bit_f(const si32_bit_t bit);

/** @} */

#endif /* SI32_TMR_H */
