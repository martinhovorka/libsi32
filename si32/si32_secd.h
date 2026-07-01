// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_secd.h
 * @brief Secondary-value protection: dual-store compare, inverse coding, and heartbeat.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Secondary-value protection patterns for detecting silent data
 * corruption in safety-critical variables.  This header provides
 * operations to:
 *
 *  - write to a dual-store pair (value + complement) atomically;
 *  - compare dual-store copies and detect mismatch;
 *  - encode a value using bitwise inverse coding;
 *  - decode and validate inverse-coded values;
 *  - advance and validate heartbeat (alive) counters;
 *  - compute XOR-fold integrity checks over value/ID pairs;
 *  - compare independently-derived diverse computations;
 *  - detect stale data via age-of-information thresholds.
 *
 * Dual-store and inverse-code patterns provide hardware-fault
 * detection for single-bit upsets in RAM and register files.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_SECD_H
#define SI32_SECD_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup secd SECDED ECC for 32-bit Memory Words
 *  @brief Single-Error Correcting / Double-Error Detecting (SECDED) Hamming
 *         ECC for protecting 32-bit data words in safety-critical memory,
 *         targeting CENELEC SIL 4 (EN 50128), NASA NPR 7150.2 Class A,
 *         ESA ECSS-Q-ST-80C Category A, and JAXA Category I.
 *
 *  @par Code structure -- (39,32) SECDED
 *  A 32-bit data word is encoded with 7 Hamming parity check bits (positions
 *  P1, P2, P4, P8, P16, P32, P64 in the extended codeword) to form a
 *  39-bit codeword.  An additional overall parity bit (bit 0 of the ECC byte)
 *  extends the code to full SECDED, distinguishing single-bit correctable
 *  errors (SEC) from uncorrectable double-bit errors (DED).
 *
 *  The ECC bits are returned and passed separately from the data word so that
 *  callers can store them in a dedicated ECC SRAM or register alongside the
 *  protected word.
 *
 *  @par Syndrome interpretation
 *  - syndrome == 0, overall_parity == 0 -> no error
 *  - syndrome != 0, overall_parity == 1 -> SEC (single correctable bit)
 *  - syndrome != 0, overall_parity == 0 -> DED (double error -- uncorrectable)
 *  - syndrome == 0, overall_parity == 1 -> single-bit error in ECC bits only
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_fixed.h
 *  @see si32_math.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                    | Effect                       | Detection                       | Mitigation                                                                                           |
 *  |---------------------------------|------------------------------|---------------------------------|------------------------------------------------------------------------------------------------------|
 *  | Single-bit error undetected     | Corrupted word used as valid | SECDED Hamming parity check     | Syndrome decode and correct                                                                          |
 *  | Double-bit error miscorrected   | Silent data corruption       | Double-error detection flag     | On success, *is_double_error == SI32_TRUE; callers must test this flag after every correct_32_f call |
 *  | NULL pointer passed             | No ECC operation performed   | NULL check at entry             | Return SI32_ERROR_NULL_POINTER                                                                       |
 *  | Syndrome lookup table corrupted | Wrong bit position corrected | CRC over syndrome table at init | BIST verification at startup                                                                         |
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

/**
 * @brief Encode a 32-bit data word with (39,32) Hamming ECC.
 *
 * Computes check bits covering the 32-bit data word using a position-weighted
 * XOR scheme and returns them in @p ecc.  The overall parity for SECDED must
 * be computed separately via si32_sec_parity_word_f().
 *
 * @param[in]  data  32-bit data word to protect.
 * @param[out] ecc   Pointer to store the computed check bits.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SEC_001}
 */
si32_error_t si32_sec_encode_32_f(const si32_t data, si32_t* const ecc);

/**
 * @brief Compute the error syndrome for a stored (data, ECC) pair.
 *
 * XORs the recomputed check bits against the stored ECC to produce a
 * 7-bit syndrome word.  A zero syndrome (and matching overall parity)
 * means no error was detected.
 *
 * @param[in]  data      32-bit data word read from memory.
 * @param[in]  ecc       8-bit ECC byte stored alongside the data.
 * @param[out] syndrome  Pointer to store the 7-bit syndrome (0 = no error).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SEC_002}
 */
si32_error_t si32_sec_syndrome_32_f(const si32_t data, const si32_t ecc, si32_t* const syndrome);

/**
 * @brief Correct a single-bit error in a 32-bit data word using the syndrome.
 *
 * If the syndrome indicates a single-bit error in the data word, the
 * affected bit is flipped in @p corrected.  If the error is in an ECC bit
 * only, the data is returned unchanged.
 *
 * The caller must check @p is_double_error and take system-level action
 * (e.g. reset or safe state) if a double-bit error is indicated.
 *
 * @param[in]  data             32-bit data word read from memory.
 * @param[in]  syndrome         7-bit syndrome (from si32_sec_syndrome_32_f).
 * @param[in]  overall_parity   Overall parity check result (1 = odd parity ok).
 * @param[out] corrected        Pointer to store the corrected 32-bit data word.
 * @param[out] is_double_error  Pointer to store SI32_TRUE if DED was detected.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On SI32_SUCCESS with *is_double_error == SI32_FALSE, *corrected contains the ECC-corrected 32-bit word. On SI32_SUCCESS with *is_double_error == SI32_TRUE (double-bit error detected, uncorrectable), *corrected is set to the input data word unchanged.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SEC_003}
 */
si32_error_t si32_sec_correct_32_f(const si32_t data, const si32_t syndrome, const si32_bool_t overall_parity,
                                   si32_t* const corrected, si32_bool_t* const is_double_error);

/**
 * @brief Compute the overall parity bit across a 32-bit word.
 *
 * Returns 1 if the number of set bits is odd, 0 if even.  Used as the
 * 8th ECC bit in SECDED encoding to enable double-error detection.
 *
 * @param[in] data 32-bit data word.
 * @return 1 (odd parity) or 0 (even parity).
 * @req{SEC_004}
 */
SI32_ATTR_CONST si32_t si32_sec_parity_word_f(const si32_t data);

/**
 * @brief Test whether a syndrome and overall parity indicate a double-bit error.
 *
 * Encodes the SECDED rule:
 *   DED <-> (syndrome != 0) AND (overall_parity == 0)
 *
 * @param[in] syndrome        7-bit syndrome value.
 * @param[in] overall_parity  Overall parity check bit (0 or 1).
 * @return SI32_TRUE if a double-bit error is detected (uncorrectable), SI32_FALSE otherwise.
 * @req{SEC_005}
 */
SI32_ATTR_CONST si32_bool_t si32_sec_is_double_error_f(const si32_t syndrome, const si32_bool_t overall_parity);

/**
 * @brief Test whether a syndrome and overall parity indicate a single-bit error.
 *
 * Encodes the SECDED rule:
 *   SEC <-> (syndrome != 0) AND (overall_parity == 1)
 *
 * @param[in] syndrome        7-bit syndrome value.
 * @param[in] overall_parity  Overall parity check bit (0 or 1).
 * @return SI32_TRUE if a single-bit correctable error is detected, SI32_FALSE otherwise.
 * @req{SEC_006}
 */
SI32_ATTR_CONST si32_bool_t si32_sec_is_single_error_f(const si32_t syndrome, const si32_bool_t overall_parity);

/**
 * @brief Test whether a syndrome and overall parity indicate an ECC-only bit error.
 *
 * An ECC-only error occurs when syndrome != 0, overall_parity == 1, and
 * the syndrome does not point to a data-bit position (i.e. syndrome < 1
 * or syndrome > 32), meaning the error is in a check bit and data is intact.
 *
 * @param[in] syndrome        7-bit syndrome value.
 * @param[in] overall_parity  Overall parity check bit (0 or 1).
 * @return SI32_TRUE if the error is confined to an ECC bit (data is intact), SI32_FALSE otherwise.
 * @req{SEC_007}
 */
SI32_ATTR_CONST si32_bool_t si32_sec_ecc_only_error_f(const si32_t syndrome, const si32_bool_t overall_parity);

/**
 * @brief Return the error count (0, 1, or 2) implied by syndrome and overall parity.
 *
 * Convenience wrapper encoding the full SECDED decision table:
 * - 0 -> no error
 * - 1 -> single correctable error (or ECC-only error)
 * - 2 -> double uncorrectable error
 *
 * @param[in]  syndrome        7-bit syndrome value.
 * @param[in]  overall_parity  Overall parity check bit (0 or 1).
 * @param[out] result          Pointer to store the error count (0, 1, or 2).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result is 0 (no error), 1 (correctable single-bit error), or 2 (double-bit error).
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SEC_008}
 */
si32_error_t si32_sec_count_errors_f(const si32_t syndrome, const si32_bool_t overall_parity, si32_t* const result);

/**
 * @brief Encode a 16-bit data word with (22,16) Hamming ECC.
 *
 * Computes check bits covering the 16-bit data word using a position-weighted
 * XOR scheme: each set bit @p i (0..15) contributes weight @c (i+6) to the
 * accumulator, producing check bits aligned with bit positions 6..21 of the
 * 32-bit syndrome space.  Returns them in @p ecc.  The overall parity for
 * SECDED must be computed separately via si32_sec_parity_word_f().
 *
 * @param[in]  data  16-bit data word to protect (low 16 bits used).
 * @param[out] ecc   Pointer to store the computed check bits.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SEC_009}
 */
si32_error_t si32_sec_encode_16_f(const si32_t data, si32_t* const ecc);

/**
 * @brief Flip a single bit at @p bit_pos in @p data for fault-injection testing.
 *
 * Inverts exactly one bit of the data word.  Intended for BIST and
 * fault-injection test harnesses that verify ECC correction and detection.
 *
 * @param[in]  data     32-bit data word.
 * @param[in]  bit_pos  Bit position to flip (0..31).
 * @param[out] result   Pointer to store the modified data word.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SEC_010}
 */
si32_error_t si32_sec_flip_bit_f(const si32_t data, const si32_t bit_pos, si32_t* const result);

/** @} */

#endif /* SI32_SECD_H */
