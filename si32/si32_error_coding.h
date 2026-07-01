// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_error_coding.h
 * @brief Error-detection and correction: CRC, Hamming, Reed-Solomon, and parity.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Error-detection and error-correction coding primitives for data links
 * and non-volatile storage.  This header provides operations to:
 *
 *  - finalize and combine CRC-32 (IEEE 802.3) and CRC-32C (Castagnoli)
 *    checksums, including single-byte update steps;
 *  - finalize and combine CRC-16/CCITT checksums;
 *  - compute Adler-32 and Fletcher-32 running checksums;
 *  - compute Hamming(7,4) syndrome for single-error correction;
 *  - multiply GF(2^8) elements and evaluate polynomials for
 *    Reed-Solomon workflows;
 *  - interleave and de-interleave bytes for burst-error spreading;
 *  - compute Golay(24,12) parity and syndrome;
 *  - verify complemented-pair integrity in constant time;
 *  - compute XOR longitudinal parity over word arrays;
 *  - validate CRC residues against expected values.
 *
 * Each function performs one step or finalization; the caller manages
 * running state and buffer iteration.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_ERROR_CODING_H
#define SI32_ERROR_CODING_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup error_coding Error Detection and Coding Theory
 *  @brief Checksums, code syndromes, and lightweight ECC building blocks.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_e2e.h
 *  @see si32_integrity.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                         | Effect                       | Detection                        | Mitigation                         |
 *  |--------------------------------------|------------------------------|----------------------------------|------------------------------------|
 *  | Single-bit error in coded word       | Parity/Hamming detects       | Syndrome identifies bit position | Correct and return                 |
 *  | Multi-bit error beyond code distance | Undetectable or miscorrected | Code distance limits detection   | Use stronger code or redundancy    |
 *  | NULL pointer passed                  | No result written            | NULL check at entry              | Return SI32_ERROR_NULL_POINTER     |
 *  | Invalid code parameter               | Unexpected encode/decode     | Argument validation              | Return SI32_ERROR_INVALID_ARGUMENT |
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
 *  - Types: CHAR_BIT == 8; type widths match stdint.h definitions. Required by all CRC step and RS GF(256) functions.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Finalize a CRC-32 checksum (invert residual).
 *
 * Implements a step of CRC computation using polynomial division. The caller
 * manages the running CRC state across data segments.
 *
 * @param[in] crc Running CRC state.
 * @return Finalized CRC-32 value.
 * @req{COD_015}
 */
SI32_ATTR_CONST si32_t si32_cod_crc32_finalize_f(const si32_t crc);

/**
 * @brief Combine two finalised CRC-32 values into the CRC of the concatenation.
 *
 * Computes @c CRC(A||B) from @c CRC(A), @c CRC(B), and the byte length of B
 * without requiring access to the original data.  The algorithm uses GF(2)
 * matrix exponentiation (binary-exponentiation of the CRC shift operator) to
 * advance @p crc_left by @p right_length zero bytes, then XORs the result
 * with @p crc_right.  This is the standard method described by Mark Adler in
 * zlib (crc32_combine) for IEEE 802.3 CRC-32.
 *
 * Both input CRCs must be in the finalised form (i.e. after
 * si32_cod_crc32_finalize_f has been applied).  The returned combined value
 * is also in finalised form and equals the CRC that would have been obtained
 * by processing A followed by B in a single pass.
 *
 * @param[in]  crc_left     Finalised CRC-32 of the first segment.
 * @param[in]  crc_right    Finalised CRC-32 of the second segment.
 * @param[in]  right_length Length in bytes of the second segment (must be >= 0).
 * @param[out] result       Pointer to store the combined CRC-32.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER,
 *         or SI32_ERROR_INVALID_ARGUMENT if @p right_length < 0.
 * @post On success, *result equals CRC-32 of the concatenated data A||B.
 * @post On any error return, *result is unchanged.
 * @note Complexity: O(log(right_length)) (binary-exponentiation of the CRC shift matrix).
 * @req{COD_001}
 */
si32_error_t si32_cod_crc32_combine_f(const si32_t crc_left, const si32_t crc_right, const si32_t right_length,
                                      si32_t* const result);

/**
 * @brief Finalize a CRC-32C (Castagnoli) checksum.
 *
 * Implements a step of CRC computation using polynomial division. The caller
 * manages the running CRC state across data segments.
 *
 * @param[in] crc Running CRC-32C state.
 * @return Finalized CRC-32C value.
 * @req{COD_017}
 */
SI32_ATTR_CONST si32_t si32_cod_crc32c_finalize_f(const si32_t crc);

/**
 * @brief Single-byte step of the Adler-32 checksum.
 *
 * Splits the 32-bit state into s1 (low 16 bits) and s2 (high 16 bits),
 * updates s1 = (s1 + byte) mod 65521 and s2 = (s2 + s1) mod 65521,
 * then repacks both halves.
 *
 * @param[in] state Current Adler-32 state (initial: 1).
 * @param[in] byte  Next data byte.
 * @return Updated Adler-32 state.
 * @req{COD_024}
 */
SI32_ATTR_CONST si32_t si32_cod_adler32_step_f(const si32_t state, const si32_u8_t byte);

/**
 * @brief Single-word step of the Fletcher-32 checksum.
 *
 * Splits the 32-bit state into s1 (low 16 bits) and s2 (high 16 bits),
 * updates s1 = (s1 + word) mod 65535 and s2 = (s2 + s1) mod 65535,
 * then repacks both halves.
 *
 * @param[in] state Current Fletcher-32 state (initial: 0).
 * @param[in] word  Next 16-bit data word.
 * @return Updated Fletcher-32 state.
 * @req{COD_025}
 */
SI32_ATTR_CONST si32_t si32_cod_fletcher32_step_f(const si32_t state, const si32_u16_t word);

/**
 * @brief Compute the syndrome of a Hamming(7,4) codeword.
 *
 * XORs the three parity bits to produce a 3-bit syndrome that
 * identifies the error position (0 = no error).
 *
 * @param[in]  code   7-bit codeword stored in the lower bits.
 * @param[out] result Pointer to store the 3-bit syndrome (0 = no error; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the 3-bit syndrome (0 = no error).
 * @post On any error return, *result is unchanged.
 * @req{COD_002}
 */
si32_error_t si32_cod_hamming_syndrome_7_4_f(const si32_t code, si32_t* const result);

/**
 * @brief Interleave bytes from a linear buffer by a given stride.
 *
 * Rearranges bytes so that consecutive bytes in the source are spread
 * stride positions apart in the output, distributing burst errors
 * across multiple codewords.
 *
 * @param[in]  input        Source byte array (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]  input_length Length of the source array (if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[in]  stride       Interleaving stride (number of sub-blocks; if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] output       Destination byte array (same length as input; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *output contains the interleaved bytes.
 * @post On any error return, *output is unchanged.
 * @note Complexity: O(input_length).
 * @req{COD_003}
 */
si32_error_t si32_cod_interleave_bytes_f(const si32_u8_t* const input, const si32_t input_length, const si32_t stride,
                                         si32_u8_t* const output);

/**
 * @brief De-interleave bytes back to linear order.
 *
 * Inverse of si32_cod_interleave_bytes_f: gathers bytes from
 * stride-separated positions back into consecutive order.
 *
 * @param[in]  input        Source interleaved byte array (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]  input_length Length of the source array (if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[in]  stride       Interleaving stride used during interleaving (if <= 0, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] output       Destination byte array (same length as input; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *output contains the de-interleaved bytes.
 * @post On any error return, *output is unchanged.
 * @note Complexity: O(input_length).
 * @req{COD_004}
 */
si32_error_t si32_cod_deinterleave_bytes_f(const si32_u8_t* const input, const si32_t input_length, const si32_t stride,
                                           si32_u8_t* const output);

/**
 * @brief Multiply two elements in GF(2^8) used by Reed-Solomon codes.
 *
 * Carry-less multiplication with modular reduction by the RS generator
 * polynomial. Inputs are masked to [0, 255].
 *
 * @param[in]  left   First operand (0..255).
 * @param[in]  right  Second operand (0..255).
 * @param[out] result Pointer to store the product in GF(256) (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the GF(256) product.
 * @post On any error return, *result is unchanged.
 * @req{COD_005}
 */
si32_error_t si32_cod_rs_gf256_mul_f(const si32_t left, const si32_t right, si32_t* const result);

/**
 * @brief Evaluate a polynomial over GF(2^8) at a given point.
 *
 * Horner evaluation: iterates coefficients from highest to lowest degree,
 * accumulating via GF(2^8) multiply-and-XOR.
 *
 * @param[in]  coefficients Array of polynomial coefficients (GF(256) elements; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]  count        Number of coefficients (if < 1, SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[in]  point        Evaluation point (0..255).
 * @param[out] result       Pointer to store the evaluation result (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the GF(256) polynomial evaluation.
 * @post On any error return, *result is unchanged.
 * @note Complexity: O(count) (Horner evaluation).
 * @req{COD_006}
 */
si32_error_t si32_cod_rs_poly_eval_f(const si32_t* const coefficients, const si32_t count, const si32_t point,
                                     si32_t* const result);

/**
 * @brief Finalize a CRC-16 accumulator.
 *
 * Implements a step of CRC computation using polynomial division. The caller
 * manages the running CRC state across data segments.
 *
 * @param[in] crc Running CRC-16 state.
 * @return Finalized CRC-16 value (value in [0, 65535]).
 * @req{COD_019}
 */
SI32_ATTR_CONST si32_t si32_cod_crc16_finalize_f(const si32_t crc);

/**
 * @brief Update a running CRC-16/CCITT state with one byte.
 *
 * @param[in] crc  Running CRC-16 state (initialize to 0xFFFF).
 * @param[in] byte Input byte.
 * @return Updated CRC-16 state (value in [0, 65535]).
 * @req{COD_026}
 */
SI32_ATTR_CONST si32_t si32_cod_crc16_step_f(const si32_t crc, const si32_u8_t byte);

/**
 * @brief Combine two CRC-16 values as if the input buffers were concatenated.
 *
 * Implements a step of CRC computation using polynomial division. The caller
 * manages the running CRC state across data segments.
 *
 * @param[in]  crc_left      CRC of the first segment.
 * @param[in]  crc_right     CRC of the second segment.
 * @param[in]  right_length  Length of the second segment in bytes.
 * @param[out] result        Pointer to store combined CRC (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the combined CRC-16.
 * @post On any error return, *result is unchanged.
 * @req{COD_007}
 */
si32_error_t si32_cod_crc16_combine_f(const si32_t crc_left, const si32_t crc_right, const si32_t right_length,
                                      si32_t* const result);

/**
 * @brief Test whether a CRC-32 value matches a required residue.
 *
 * Implements a step of CRC computation using polynomial division. The caller
 * manages the running CRC state across data segments.
 *
 * @param[in] crc      Final or intermediate CRC value.
 * @param[in] residue  Expected residue.
 * @return SI32_TRUE if the residue matches, SI32_FALSE otherwise.
 * @req{COD_008}
 */
SI32_ATTR_CONST si32_bool_t si32_cod_crc32_residue_ok_f(const si32_t crc, const si32_t residue);

/**
 * @brief Finalize a Fletcher-32 accumulator.
 *
 * Returns the accumulator state unchanged (identity finalizer).
 *
 * @param[in] state Running Fletcher-32 state.
 * @return Finalized checksum value.
 * @req{COD_027}
 */
SI32_ATTR_CONST si32_t si32_cod_fletcher32_finalize_f(const si32_t state);

/**
 * @brief Finalize an Adler-32 accumulator.
 *
 * Returns the accumulator state unchanged (identity finalizer).
 *
 * @param[in] state Running Adler-32 state.
 * @return Finalized checksum value.
 * @req{COD_028}
 */
SI32_ATTR_CONST si32_t si32_cod_adler32_finalize_f(const si32_t state);

/**
 * @brief Map linear index to interleaved block index.
 *
 * Computes (index % rows) * cols + (index / rows), transposing a
 * row-major linear index into a column-major interleaved index.
 *
 * @param[in]  index   Linear element index (if outside [0, rows*cols), SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[in]  rows    Number of interleave rows (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[in]  cols    Number of interleave columns (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[out] result  Pointer to store interleaved index (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_DOMAIN.
 * @post On success, *result contains the interleaved index.
 * @post On any error return, *result is unchanged.
 * @req{COD_009}
 */
si32_error_t si32_cod_interleave_block_index_f(const si32_t index, const si32_t rows, const si32_t cols,
                                               si32_t* const result);

/**
 * @brief Map interleaved block index back to linear order.
 *
 * Inverse of si32_cod_interleave_block_index_f: computes
 * (index % cols) * rows + (index / cols).
 *
 * @param[in]  index   Interleaved element index (if outside [0, rows*cols), SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[in]  rows    Number of interleave rows (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[in]  cols    Number of interleave columns (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[out] result  Pointer to store linear index (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_DOMAIN.
 * @post On success, *result contains the linear index.
 * @post On any error return, *result is unchanged.
 * @req{COD_010}
 */
si32_error_t si32_cod_deinterleave_block_index_f(const si32_t index, const si32_t rows, const si32_t cols,
                                                 si32_t* const result);

/**
 * @brief Compute Golay(24,12)-style syndrome for a packed word.
 *
 * XOR-feedback shift-register computation of the 12-bit syndrome
 * from a 24-bit Golay codeword.
 *
 * @param[in]  word    Packed codeword.
 * @param[out] result  Pointer to store syndrome (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the 12-bit Golay syndrome.
 * @post On any error return, *result is unchanged.
 * @req{COD_011}
 */
si32_error_t si32_cod_golay24_syndrome_f(const si32_t word, si32_t* const result);

/**
 * @brief Compute parity bits for Golay(24,12)-style encoding.
 *
 * Generates the 12-bit parity field from 12-bit data using the
 * Golay generator matrix.
 *
 * @param[in]  data    Packed data bits.
 * @param[out] result  Pointer to store parity field (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the 12-bit Golay parity field.
 * @post On any error return, *result is unchanged.
 * @req{COD_012}
 */
si32_error_t si32_cod_golay24_parity_f(const si32_t data, si32_t* const result);

/**
 * @brief Single-byte CRC-32 update step (IEEE 802.3 / Ethernet polynomial 0xEDB88320).
 *
 * Updates a running CRC-32 accumulator with one input byte.
 * Initial value: 0xFFFFFFFF.  Finalization: XOR with 0xFFFFFFFF.
 *
 * @param[in] crc  Current CRC-32 accumulator (initial: 0xFFFFFFFF).
 * @param[in] byte Input data byte.
 * @return Updated CRC-32 accumulator.
 * @req{COD_029}
 */
SI32_ATTR_CONST si32_t si32_cod_crc32_step_f(const si32_t crc, const si32_u8_t byte);

/**
 * @brief Single-byte CRC-32C (Castagnoli) update step (polynomial 0x82F63B78).
 *
 * CRC-32C is used in iSCSI, SCTP, and NVMe.  It provides the same Hamming
 * distance as CRC-32 but with better error detection for certain data patterns.
 * Initial value: 0xFFFFFFFF.  Finalization: XOR with 0xFFFFFFFF.
 *
 * @param[in] crc  Current CRC-32C accumulator (initial: 0xFFFFFFFF).
 * @param[in] byte Input data byte.
 * @return Updated CRC-32C accumulator.
 * @req{COD_030}
 */
SI32_ATTR_CONST si32_t si32_cod_crc32c_step_f(const si32_t crc, const si32_u8_t byte);

/**
 * @brief Constant-time verify that @p value equals the bitwise complement of @p inv_copy.
 *
 * Safety-critical storage schemes store both a value and its one's-complement
 * (bitwise-inverted copy) to detect Single-Event Upsets and write errors.
 * This function checks `value == ~inv_copy` in constant time (no early exit).
 *
 * @param[in] value    Original stored value.
 * @param[in] inv_copy Bitwise-inverted safety copy.
 * @return SI32_TRUE if the pair is consistent (value == ~inv_copy), SI32_FALSE otherwise.
 * @req{COD_013}
 */
SI32_ATTR_CONST si32_bool_t si32_cod_inverted_copy_check_f(const si32_t value, const si32_t inv_copy);

/**
 * @brief Compute XOR longitudinal parity over a word array.
 *
 * Reduces all @p count words by XOR and writes the parity word to @p result.
 * The resulting word can be stored as a parity record; reading the array
 * plus parity record and XOR-ing again shall yield 0 if no word was flipped.
 *
 * @param[in]  words   Pointer to the array of 32-bit words (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in]  count   Number of words (if <= 0, SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[out] result  Pointer to store the XOR parity word (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (count <= 0).
 * @note Complexity: O(count) (linear scan over all words).
 * @post On success, *result contains the XOR parity word.
 * @post On any error return, *result is unchanged.
 * @req{COD_014}
 */
si32_error_t si32_cod_longitudinal_parity_f(const si32_t* const words, const si32_t count, si32_t* const result);

/** @} */

#endif /* SI32_ERROR_CODING_H */
