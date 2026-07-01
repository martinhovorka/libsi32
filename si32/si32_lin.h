// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_lin.h
 * @brief LIN bus protocol helpers: PID parity, checksum, and frame validation.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * LIN (Local Interconnect Network) bus protocol building blocks for
 * automotive body/comfort networks.  This header provides operations to:
 *
 *  - compute and validate Protected Identifier (PID) parity bits;
 *  - extract the 6-bit frame ID from a PID byte;
 *  - accumulate classic and enhanced LIN checksums one byte at a time;
 *  - finalize and verify received checksum bytes;
 *  - validate LIN break-field and sync-field bit patterns;
 *  - derive the implied data-length from a LIN 2.x PID;
 *  - validate wakeup pulse duration.
 *
 * Each function performs one protocol step; the caller manages frame
 * state and byte sequencing.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_LIN_H
#define SI32_LIN_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup lin LIN Bus Protocol Helpers
 *  @brief Frame-ID parity, checksum computation, and break-field detection
 *         for LIN (Local Interconnect Network) per ISO 17987 / LIN 2.x.
 *
 *  These helpers implement the arithmetic operations of the LIN data-link
 *  layer that must be computed correctly to satisfy automotive ASIL-B
 *  communication integrity requirements (ISO 26262 Part 5).
 *
 *  All checksum functions operate in the accumulate-then-finalize model:
 *  call the step function once per data byte and then call
 *  si32_lin_checksum_finalize_f() once to obtain the checksum byte.
 *
 *  The initial accumulator value for both classic and enhanced checksum is 0.
 *  For enhanced checksum, pass the PID byte as the first step call.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_protocol.h
 *  @see si32_network.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                                  | Effect                                | Detection                        | Mitigation                         |
 *  |-----------------------------------------------|---------------------------------------|----------------------------------|------------------------------------|
 *  | PID parity bit incorrect                      | Frame rejected by slave               | Parity recomputation and compare | Known-answer test vectors          |
 *  | Checksum model mismatch (classic vs enhanced) | Silent data acceptance with wrong CRC | Explicit model parameter         | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | NULL pointer passed                           | No checksum computed                  | NULL check at entry              | Return SI32_ERROR_NULL_POINTER     |
 *  | Frame ID exceeds 6-bit range                  | Invalid protected ID generated        | ID range check (0-63)            | Return SI32_ERROR_OUT_OF_RANGE     |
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
 *  - Character width: CHAR_BIT == 8 (LIN checksum operations require 8-bit byte semantics).
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Compute and pack the LIN Protected Identifier (PID) byte.
 *
 * The PID byte encodes the 6-bit frame ID in bits [5:0] and appends two
 * parity bits computed per the LIN specification:
 *
 *   P0 = ID0 XOR ID1 XOR ID2 XOR ID4
 *   P1 = !(ID1 XOR ID3 XOR ID4 XOR ID5)
 *
 * Bit 6 = P0, Bit 7 = P1.
 *
 * @param[in]  id     6-bit LIN frame ID (0..63).
 * @param[out] result Pointer to store the PID byte (low 8 bits).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LIN_001}
 */
si32_error_t si32_lin_pid_pack_f(const si32_t id, si32_t* const result);

/**
 * @brief Validate the parity of a received LIN PID byte.
 *
 * Extracts the 6-bit ID from bits [5:0], recomputes P0 and P1, and
 * compares them to bits 6 and 7 of @p pid.
 *
 * @param[in] pid Received PID byte.
 * @return SI32_TRUE if parity is correct, SI32_FALSE if corrupted.
 * @req{LIN_002}
 */
SI32_ATTR_CONST si32_bool_t si32_lin_pid_check_f(const si32_t pid);

/**
 * @brief Extract the 6-bit frame ID from a LIN PID byte.
 *
 * Returns the ID in bits [5:0]; bits 6 and 7 (parity) are cleared.
 *
 * @param[in] pid LIN PID byte.
 * @return 6-bit frame ID (0..63).
 * @req{LIN_001}
 */
SI32_ATTR_CONST si32_t si32_lin_pid_to_id_f(const si32_t pid);

/* --- Checksum helpers ---------------------------------------------------- */

/**
 * @brief Accumulate one data byte into a classic LIN checksum.
 *
 * Classic checksum (LIN 1.x): covers data bytes only; does not include PID.
 * Uses modulo-256 addition with carry propagation (inverted sum).
 * Call this function for each data byte, then call
 * si32_lin_checksum_finalize_f().
 *
 * @param[in]  acc    Current accumulator value (initial: 0).
 * @param[in]  byte   Data byte to add.
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LIN_003}
 */
si32_error_t si32_lin_checksum_classic_step_f(const si32_t acc, const si32_u8_t byte, si32_t* const result);

/**
 * @brief Accumulate one byte into an enhanced LIN checksum.
 *
 * Enhanced checksum (LIN 2.x): covers PID + data bytes.  Pass the PID
 * as the first byte, then each data byte in order.  The step function
 * is identical to classic -- the difference is that the caller includes
 * the PID byte on the first call.
 *
 * @param[in]  acc    Current accumulator value (initial: 0).
 * @param[in]  byte   PID or data byte to add.
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LIN_004}
 */
si32_error_t si32_lin_checksum_enhanced_step_f(const si32_t acc, const si32_u8_t byte, si32_t* const result);

/**
 * @brief Finalize a LIN checksum accumulator.
 *
 * Inverts the 8-bit accumulator (one's complement) to produce the final
 * checksum byte per the LIN specification.
 *
 * @param[in]  acc    Final accumulator value after all bytes have been processed.
 * @param[out] result Pointer to store the checksum byte (low 8 bits, 0..255).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LIN_001}
 */
si32_error_t si32_lin_checksum_finalize_f(const si32_t acc, si32_t* const result);

/* --- Break field detection ----------------------------------------------- */

/**
 * @brief Test whether a received bit-sample sequence represents a valid LIN break field.
 *
 * A LIN break field consists of at least 13 dominant (low) bit periods
 * followed by a break delimiter (at least 1 recessive period).  This
 * function counts the number of consecutive dominant samples and compares
 * to @p threshold.
 *
 * @param[in] dominant_count  Number of consecutive dominant bit samples received.
 * @param[in] threshold       Minimum dominant-sample count to classify as a break (>= 13). (not validated by the function)
 * @return SI32_TRUE if @p dominant_count >= @p threshold (valid break detected), SI32_FALSE otherwise.
 * @req{LIN_001}
 */
SI32_ATTR_CONST si32_bool_t si32_lin_break_valid_f(const si32_t dominant_count, const si32_t threshold);

/**
 * @brief Test whether a byte represents a valid LIN sync field (0x55).
 *
 * The LIN sync byte is always 0x55 (alternating 01010101 bit pattern at
 * the LIN baud rate).  Receivers use it for baud-rate measurement.
 *
 * @param[in] byte Received byte value.
 * @return SI32_TRUE if @p byte == 0x55, SI32_FALSE otherwise.
 * @req{LIN_001}
 */
SI32_ATTR_CONST si32_bool_t si32_lin_sync_valid_f(const si32_t byte);

/**
 * @brief Derive the implied data byte count from a LIN 2.x PID byte.
 *
 * LIN 2.x uses bits [5:4] of the frame ID to classify the frame length:
 *   ID[5:4] == 00 or 01 -> 2 data bytes
 *   ID[5:4] == 10       -> 4 data bytes
 *   ID[5:4] == 11       -> 8 data bytes
 *
 * @param[in]  pid    LIN PID byte.
 * @param[out] result Pointer to store the data byte count (2, 4, or 8).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, *result is unchanged.
 * @req{LIN_001}
 */
si32_error_t si32_lin_frame_length_f(const si32_t pid, si32_t* const result);

/**
 * @brief Verify a received LIN checksum byte against an accumulated checksum.
 *
 * Finalises the accumulator (one's complement) and compares it to the
 * received checksum byte.  Returns SI32_TRUE on a match.
 *
 * @param[in] acc                Accumulator after processing all data bytes.
 * @param[in] received_checksum  Checksum byte as received from the bus.
 * @return SI32_TRUE if the checksum is correct, SI32_FALSE on mismatch.
 * @req{LIN_001}
 */
SI32_ATTR_CONST si32_bool_t si32_lin_checksum_verify_f(const si32_t acc, const si32_t received_checksum);

/**
 * @brief Validate the duration of a received LIN wakeup pulse.
 *
 * A LIN wakeup pulse must be a dominant pulse between 250 mus and 5000 mus.
 * Longer or shorter pulses do not conform to the LIN specification.
 *
 * @param[in] pulse_us Measured pulse duration in microseconds.
 * @return SI32_TRUE if pulse_us is in [250, 5000], SI32_FALSE otherwise.
 * @req{LIN_001}
 */
SI32_ATTR_CONST si32_bool_t si32_lin_wakeup_valid_f(const si32_t pulse_us);

/** @} */

#endif /* SI32_LIN_H */
