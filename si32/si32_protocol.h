// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_protocol.h
 * @brief Protocol helpers: framing, sequence numbers, checksums, and field packing.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Byte-stream protocol framing helpers for UART, SPI, and CAN message
 * assembly and disassembly.  This header provides operations to:
 *
 *  - step COBS (Consistent Overhead Byte Stuffing) encode and decode;
 *  - step SLIP (Serial Line IP) escape and unescape transforms;
 *  - advance and validate sequence numbers with modular wrap;
 *  - accumulate CRC frame-check sequences one byte at a time;
 *  - perform generic byte-stuffing escape/unescape;
 *  - pack and unpack multi-byte fields in big-endian or little-endian
 *    order;
 *  - validate frame length against protocol limits;
 *  - detect sync-word patterns in a byte stream;
 *  - compute bus clock dividers for target baud rates;
 *  - validate preamble byte sequences.
 *
 * Each function performs one protocol step; the caller manages framing
 * state, buffers, and transport I/O.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_PROTOCOL_H
#define SI32_PROTOCOL_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup protocol Framing and Transport-Field Helpers
 *  @brief Lightweight protocol-framing, parity, and industrial bus-field helpers
 *         for byte-oriented and word-oriented transports.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_network.h
 *  @see si32_lin.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                      | Effect                                | Detection                         | Mitigation                      |
 *  |-----------------------------------|---------------------------------------|-----------------------------------|---------------------------------|
 *  | Sequence number wrap undetected   | Duplicate or reordered frame accepted | Wrap-safe sequence comparison     | Sliding-window acceptance check |
 *  | Frame checksum mismatch           | Corrupted payload delivered           | Checksum verification at receiver | Return SI32_ERROR_DOMAIN        |
 *  | NULL pointer passed               | No frame packed/unpacked              | NULL check at entry               | Return SI32_ERROR_NULL_POINTER  |
 *  | Field offset exceeds frame length | Out-of-bounds read/write              | Offset + width <= length check    | Return SI32_ERROR_OUT_OF_RANGE  |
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
 * @brief Compute encoded size for a COBS-framed payload.
 *
 * Adds payload_length / 254 + 1 overhead bytes for COBS code-byte
 * insertion.
 *
 * @param[in]  payload_length  Raw payload length in bytes.
 * @param[out] result          Pointer to store encoded length including code bytes.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre payload_length >= 0 (checked at runtime — violation returns SI32_ERROR_INVALID_ARGUMENT).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_001}
 */
si32_error_t si32_prt_cobs_encoded_size_f(const si32_t payload_length, si32_t* const result);

/**
 * @brief Update a COBS run-length/code-byte state for one payload byte.
 *
 * If byte == 0 or the run reaches 254, flushes the current code byte
 * and starts a new run; otherwise extends the current run.
 *
 * @param[in]  run_length  Current run length since the last code byte.
 * @param[in]  byte        Next payload byte.
 * @param[out] code        Pointer to store the current/next code byte value.
 * @param[out] flush       Pointer to store whether the current run must be flushed.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre run_length >= 0
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_002}
 */
si32_error_t si32_prt_cobs_code_step_f(const si32_t run_length, const si32_u8_t byte, si32_u8_t* const code,
                                       si32_bool_t* const flush);

/**
 * @brief Compute how many bytes are emitted when SLIP-encoding one byte.
 *
 * Returns 2 if the byte equals END (0xC0) or ESC (0xDB), otherwise 1.
 *
 * @param[in] byte Raw byte value.
 * @return 1 for ordinary bytes, 2 for END/ESC escapes.
 * @req{PRT_003}
 */
SI32_ATTR_CONST si32_t si32_prt_slip_escape_size_f(const si32_u8_t byte);

/**
 * @brief Encode one byte using SLIP escaping rules.
 *
 * Maps END (0xC0) to [0xDB, 0xDC] and ESC (0xDB) to [0xDB, 0xDD];
 * all other bytes pass through unchanged.
 *
 * @param[in]  byte       Raw input byte.
 * @param[out] out0       Pointer to first output byte.
 * @param[out] out1       Pointer to second output byte when needed.
 * @param[out] out_count  Pointer to store number of emitted bytes (1 or 2).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_004}
 */
si32_error_t si32_prt_slip_encode_byte_f(const si32_u8_t byte, si32_u8_t* const out0, si32_u8_t* const out1,
                                         si32_t* const out_count);

/**
 * @brief Decode one SLIP byte with explicit escape-state tracking.
 *
 * When escape_state is set, maps 0xDC to END (0xC0) and 0xDD to
 * ESC (0xDB); otherwise, sets escape_state on receiving 0xDB.
 *
 * @param[in,out] escape_state  Pointer to current escape-state flag.
 * @param[in]     byte          Received encoded byte.
 * @param[out]    out_byte      Pointer to store decoded byte when emitted.
 * @param[out]    emitted       Pointer to store whether a decoded byte was emitted.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_005}
 */
si32_error_t si32_prt_slip_decode_step_f(si32_bool_t* const escape_state, const si32_u8_t byte,
                                         si32_u8_t* const out_byte, si32_bool_t* const emitted);

/**
 * @brief Apply HDLC bit-stuffing rules to one input bit.
 *
 * After 5 consecutive 1-bits, inserts a 0-stuffing bit; resets the
 * run counter on each 0-bit input.
 *
 * @param[in]  run_ones       Current run length of consecutive 1 bits.
 * @param[in]  bit            Next input bit.
 * @param[out] out_bits       Pointer to store emitted bits in low-order positions.
 * @param[out] out_count      Pointer to store emitted bit count (1 or 2).
 * @param[out] next_run_ones  Pointer to store updated run-of-ones state.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_006}
 */
si32_error_t si32_prt_hdlc_bitstuff_step_f(const si32_t run_ones, const si32_bool_t bit, si32_u8_t* const out_bits,
                                           si32_t* const out_count, si32_t* const next_run_ones);

/**
 * @brief Compute even UART parity bit for a byte.
 *
 * Counts the set bits in the low 8 bits of the input and returns
 * the count modulo 2, yielding even parity.
 *
 * @param[in] byte Byte value.
 * @return 0 or 1 parity bit yielding even parity.
 * @req{PRT_007}
 */
SI32_ATTR_CONST si32_t si32_prt_uart_even_parity_f(const si32_u8_t byte);

/**
 * @brief Compute odd UART parity bit for a byte.
 *
 * Returns the complement of the even parity bit (1 - even_parity),
 * yielding odd parity.
 *
 * @param[in] byte Byte value.
 * @return 0 or 1 parity bit yielding odd parity.
 * @req{PRT_008}
 */
SI32_ATTR_CONST si32_t si32_prt_uart_odd_parity_f(const si32_u8_t byte);

/**
 * @brief Convert classic CAN DLC field to payload length.
 *
 * Maps DLC values 0-8 to payload lengths 0-8; returns
 * SI32_ERROR_OUT_OF_RANGE for DLC > 8.
 *
 * @param[in]  dlc     Data length code.
 * @param[out] result  Pointer to store decoded payload length.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre dlc >= 0 AND dlc <= 8 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_009}
 */
si32_error_t si32_prt_can_dlc_to_len_f(const si32_t dlc, si32_t* const result);

/**
 * @brief Convert payload length to classic CAN DLC field.
 *
 * Maps payload lengths 0-8 to DLC values 0-8; returns
 * SI32_ERROR_OUT_OF_RANGE for length > 8.
 *
 * @param[in]  length  Payload length in bytes.
 * @param[out] result  Pointer to store the DLC encoding.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre length >= 0 AND length <= 8 (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_010}
 */
si32_error_t si32_prt_can_len_to_dlc_f(const si32_t length, si32_t* const result);

/**
 * @brief Pack an 11-bit CAN identifier with RTR/IDE control bits.
 *
 * Shifts base_id into bits [10:0] and packs RTR at bit 11 and IDE
 * at bit 12. Validates base_id fits in 11 bits.
 *
 * @param[in]  base_id  11-bit base identifier.
 * @param[in]  rtr      Remote-transmission-request flag.
 * @param[in]  ide      Identifier-extension flag.
 * @param[out] result   Pointer to store the packed identifier/control word.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre base_id <= 0x7FFU (checked at runtime — violation returns SI32_ERROR_OUT_OF_RANGE).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_011}
 */
si32_error_t si32_prt_can_id11_pack_f(const si32_t base_id, const si32_bool_t rtr, const si32_bool_t ide,
                                      si32_t* const result);

/**
 * @brief Pack a 29-bit CAN/J1939 extended identifier.
 *
 * Packs priority into bits [28:26], PGN into bits [25:8], and
 * source_address into bits [7:0].
 *
 * @param[in]  priority         Priority field.
 * @param[in]  pgn              Parameter group number.
 * @param[in]  source_address   Source address.
 * @param[out] result           Pointer to store the packed identifier.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_012}
 */
si32_error_t si32_prt_can_id29_pack_f(const si32_t priority, const si32_t pgn, const si32_t source_address,
                                      si32_t* const result);

/**
 * @brief Extract J1939 parameter-group number from a packed CAN identifier.
 *
 * Extracts bits [25:8] from the packed 29-bit CAN identifier.
 *
 * @param[in]  can_id  Packed extended identifier.
 * @param[out] result  Pointer to store the PGN.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_013}
 */
si32_error_t si32_prt_j1939_pgn_from_id_f(const si32_t can_id, si32_t* const result);

/**
 * @brief Extract J1939 source address from a packed CAN identifier.
 *
 * Extracts bits [7:0] from the packed 29-bit CAN identifier.
 *
 * @param[in]  can_id  Packed extended identifier.
 * @param[out] result  Pointer to store the source address.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_014}
 */
si32_error_t si32_prt_j1939_source_from_id_f(const si32_t can_id, si32_t* const result);

/**
 * @brief Pack an ARINC 429 word from label, SDI, data, SSM, and parity choice.
 *
 * Packs label (bits 0-7), SDI (bits 8-9), data (bits 10-28),
 * SSM (bits 29-30), and optionally computes odd parity for bit 31.
 *
 * @param[in]  label        8-bit label.
 * @param[in]  sdi          2-bit source/destination identifier.
 * @param[in]  data         19-bit data field.
 * @param[in]  ssm          2-bit sign/status matrix.
 * @param[in]  odd_parity   Whether to enforce odd parity in the result.
 * @param[out] result       Pointer to store the packed word.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_015}
 */
si32_error_t si32_prt_arinc429_word_pack_f(const si32_t label, const si32_t sdi, const si32_t data, const si32_t ssm,
                                           const si32_bool_t odd_parity, si32_t* const result);

/**
 * @brief Validate ARINC 429 odd parity.
 *
 * Computes popcount of the 32-bit word and returns SI32_TRUE when
 * the total number of set bits is odd.
 *
 * @param[in] word Packed ARINC 429 word.
 * @return SI32_TRUE if parity is valid, SI32_FALSE otherwise.
 * @req{PRT_016}
 */
SI32_ATTR_CONST si32_bool_t si32_prt_arinc429_parity_ok_f(const si32_t word);

/**
 * @brief Reverse ARINC 429 label bit order.
 *
 * Reverses the bit order of an 8-bit ARINC 429 label field. ARINC 429
 * transmits labels LSB-first, so the received bit pattern must be reversed
 * before interpreting the octal label number.
 *
 * @param[in] label 8-bit label value.
 * @return Bit-reversed label.
 * @req{PRT_017}
 */
SI32_ATTR_CONST si32_t si32_prt_arinc429_label_reverse_f(const si32_t label);

/**
 * @brief Validate odd parity of a MIL-STD-1553 word.
 *
 * Computes popcount of the 20-bit word (16 data + 4 overhead)
 * and returns SI32_TRUE when the count is odd.
 *
 * @param[in] word 16-bit or packed transport word.
 * @return SI32_TRUE if parity is valid, SI32_FALSE otherwise.
 * @req{PRT_018}
 */
SI32_ATTR_CONST si32_bool_t si32_prt_mil1553_word_parity_ok_f(const si32_t word);

/**
 * @brief Finalize a Modbus CRC-16 accumulator.
 *
 * Applies the final transformation (such as bit-reversal or XOR mask) to
 * the running CRC state to produce the wire-format CRC value ready for
 * transmission or comparison.
 *
 * @param[in] crc Running CRC state.
 * @return Finalized CRC-16 value.
 * @req{PRT_019}
 */
SI32_ATTR_CONST si32_t si32_prt_modbus_crc16_finalize_f(const si32_t crc);

/**
 * @brief Test whether a received CRC matches the computed guard value.
 *
 * Performs a constant-time comparison of the locally computed CRC against the
 * received CRC to detect data corruption during transmission.
 *
 * @param[in] crc_computed  Locally computed CRC/check value.
 * @param[in] crc_received  Received CRC/check value.
 * @return SI32_TRUE if the guard matches, SI32_FALSE otherwise.
 * @req{PRT_020}
 */
SI32_ATTR_CONST si32_bool_t si32_prt_crc_guard_ok_f(const si32_t crc_computed, const si32_t crc_received);

/**
 * @brief Encode one byte to 16 Manchester-encoded half-bits.
 *
 * Uses the 802.3 convention: 0 -> low-then-high (01), 1 -> high-then-low (10).
 * Returns the 16-bit pattern in the lower 16 bits of the result, packed as
 * pairs from MSB to LSB.  Bit 15 is the first half-bit of the MSB of the byte.
 *
 * @param[in]  byte    Input byte (only lower 8 bits used).
 * @param[out] result  Pointer to store the 16 Manchester half-bits (bits [15:0]).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_021}
 */
si32_error_t si32_prt_manchester_encode_f(const si32_t byte, si32_t* const result);

/**
 * @brief Decode one Manchester-encoded word (16 half-bits) to a byte.
 *
 * Reverses si32_prt_manchester_encode_f.  Returns SI32_ERROR_DOMAIN if
 * any adjacent half-bit pair is invalid (00 or 11 -- Manchester violation).
 *
 * @param[in]  encoded  16 half-bits in bits [15:0].
 * @param[out] result   Pointer to store the decoded byte.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (Manchester violation detected).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_022}
 */
si32_error_t si32_prt_manchester_decode_f(const si32_t encoded, si32_t* const result);

/**
 * @brief NMEA 0183 XOR checksum update step.
 *
 * Folds one byte into a running XOR checksum used by NMEA 0183 sentences.
 * The checksum covers all characters between (but not including) the '$' and
 * '*' delimiters.  Initial value: 0.
 *
 * @param[in] acc   Current running checksum (initial: 0).
 * @param[in] byte  Next input byte.
 * @return Updated checksum (bits [7:0] are valid).
 * @req{PRT_023}
 */
SI32_ATTR_CONST si32_t si32_prt_nmea_checksum_step_f(const si32_t acc, const si32_u8_t byte);

/**
 * @brief Verify a received NMEA 0183 checksum field against computed value.
 *
 * @param[in] computed  XOR checksum computed over the sentence content.
 * @param[in] received  Two-digit hex checksum parsed from the sentence.
 * @return SI32_TRUE if they match, SI32_FALSE otherwise.
 * @req{PRT_024}
 */
SI32_ATTR_CONST si32_bool_t si32_prt_nmea_checksum_ok_f(const si32_t computed, const si32_t received);

/**
 * @brief Compute the nearest smaller or equal power-of-2 SPI/I2C clock divider.
 *
 * Given a peripheral bus frequency @p bus_hz and a desired target clock
 * @p target_hz, returns the largest power-of-2 divider N such that
 * bus_hz / N <= target_hz.  Ensures the target device's maximum clock rate
 * is never exceeded.
 *
 * @param[in]  bus_hz    Peripheral bus frequency in Hz (must be > 0).
 * @param[in]  target_hz Target clock frequency in Hz (must be > 0).
 * @param[out] result    Pointer to store the divider value (always a power of 2).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre target_hz > 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_025}
 */
si32_error_t si32_prt_clock_divider_f(const si32_t bus_hz, const si32_t target_hz, si32_t* const result);

/**
 * @brief Validate a 7-bit I2C address (rejects reserved ranges).
 *
 * Returns SI32_TRUE if @p addr is a legal 7-bit I2C address.
 * Addresses 0x00-0x07 and 0x78-0x7F are reserved by the I2C standard;
 * this function rejects them.
 *
 * @param[in] addr  7-bit I2C address to validate (bits [6:0] used).
 * @return SI32_TRUE if the address is valid, SI32_FALSE if reserved.
 * @req{PRT_026}
 */
SI32_ATTR_CONST si32_bool_t si32_prt_i2c_addr_valid_f(const si32_t addr);

/**
 * @brief Compute the byte-count field value for a SLIP frame.
 *
 * SLIP (Serial Line Internet Protocol) escapes special bytes:
 *   - 0xC0 (END)  -> 0xDB 0xDC
 *   - 0xDB (ESC)  -> 0xDB 0xDD
 *
 * This function scans @p data and counts how many additional escape bytes
 * would be required to encode the payload, so the caller can pre-allocate
 * the output buffer.
 *
 * @param[in]  data    Pointer to the payload (must not be NULL).
 * @param[in]  length  Payload length in bytes (must be >= 0).
 * @param[out] result  Pointer to store the number of additional escape bytes.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PRT_027}
 */
si32_error_t si32_prt_slip_escape_count_f(const si32_u8_t* const data, const si32_t length, si32_t* const result);

/** @} */

#endif /* SI32_PROTOCOL_H */
