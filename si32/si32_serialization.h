// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_serialization.h
 * @brief Integer serialisation: pack/unpack big-/little-endian words into byte buffers.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Byte-buffer serialization for packing and unpacking integer values
 * into wire-format byte arrays.  This header provides operations to:
 *
 *  - pack 8-bit, 16-bit, and 32-bit values into byte arrays in
 *    big-endian or little-endian order;
 *  - unpack 8-bit, 16-bit, and 32-bit values from byte arrays in
 *    either byte order;
 *  - pack and unpack individual bit fields within a 32-bit word;
 *  - step array-element pack/unpack sequences;
 *  - append and validate integrity checksums on serialized data.
 *
 * All operations validate buffer bounds before access.  The caller
 * provides pre-allocated byte arrays of known capacity.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_SERIALIZATION_H
#define SI32_SERIALIZATION_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup serialization Structured Serialization and Bitstreams
 *  @brief ZigZag, varints, packed fields, and bitstream accessors.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_byte_encoding.h
 *  @see si32_endian.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                      | Effect                         | Detection                            | Mitigation                     |
 *  |-----------------------------------|--------------------------------|--------------------------------------|--------------------------------|
 *  | Buffer overrun on pack/unpack     | Write past allocated region    | Remaining-length check before write  | Return SI32_ERROR_OUT_OF_RANGE |
 *  | Endian mismatch on unpack         | Byte-swapped value interpreted | Explicit endian parameter            | Consistent encode/decode pair  |
 *  | NULL pointer passed               | No serialization performed     | NULL check at entry                  | Return SI32_ERROR_NULL_POINTER |
 *  | ZigZag decode of invalid encoding | Large spurious magnitude       | Validated unsigned-to-signed mapping | Range check after decode       |
 *  | Alignment or domain zero check    | Rejected bit alignment request | Domain check at function entry       | Return SI32_ERROR_DOMAIN       |
 *  | Varint encoding overflow          | Truncated encoded value        | 5-byte/magnitude cap at entry        | Return SI32_ERROR_OVERFLOW     |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Functions operate on explicit byte-order conversions.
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
 * @brief Encode a signed integer using ZigZag encoding.
 *
 * Maps signed values to unsigned by shifting left one bit and XORing
 * with the sign mask, producing an alternating positive/negative sequence.
 *
 * @param[in] value Signed value to encode.
 * @return ZigZag-encoded unsigned representation stored in si32_t.
 * @req{SER_001}
 */
SI32_ATTR_CONST si32_t si32_ser_zigzag_encode_f(const si32_t value);

/**
 * @brief Decode a ZigZag-encoded value back to signed integer.
 *
 * Inverts the ZigZag mapping by right-shifting one bit and XORing
 * with a sign mask derived from the lowest bit.
 *
 * @param[in] value ZigZag-encoded value.
 * @return Decoded signed integer.
 * @req{SER_002}
 */
SI32_ATTR_CONST si32_t si32_ser_zigzag_decode_f(const si32_t value);

/**
 * @brief Compute the number of bytes needed for a varint encoding of a value.
 *
 * Tests the unsigned magnitude against successive powers of 128 to
 * determine how many 7-bit groups are required (1..5 bytes).
 *
 * @param[in] value Non-negative value to measure.
 * @return Number of bytes required (1..5).
 * @req{SER_003}
 */
SI32_ATTR_CONST si32_t si32_ser_varint_size_u32_f(const si32_t value);

/**
 * @brief Encode an unsigned value as a variable-length integer (LEB128-style).
 *
 * Writes continuation bits (0x80) for each 7-bit chunk, terminating
 * with a byte without the high bit set. Encodes in 1-5 bytes
 * depending on magnitude.
 *
 * @param[in]  value         Non-negative value to encode.
 * @param[out] buffer        Output byte buffer.
 * @param[in]  buffer_size   Size of the output buffer.
 * @param[out] bytes_written Pointer to store the number of bytes written.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_004}
 */
si32_error_t si32_ser_varint_encode_u32_f(const si32_t value, si32_u8_t* const buffer, const si32_t buffer_size,
                                          si32_t* const bytes_written);

/**
 * @brief Encode a signed value as a variable-length integer (ZigZag + LEB128).
 *
 * Applies ZigZag encoding to map the signed value to unsigned, then
 * delegates to LEB128 encoding via si32_ser_varint_encode_u32_f.
 *
 * @param[in]  value         Signed value to encode.
 * @param[out] buffer        Output byte buffer.
 * @param[in]  buffer_size   Size of the output buffer.
 * @param[out] bytes_written Pointer to store the number of bytes written.
 * @note ZigZag encoding compresses small-magnitude negative numbers into fewer bytes.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_005}
 */
si32_error_t si32_ser_varint_encode_si32_f(const si32_t value, si32_u8_t* const buffer, const si32_t buffer_size,
                                           si32_t* const bytes_written);

/**
 * @brief Decode a variable-length unsigned integer from a byte buffer.
 *
 * Reads and accumulates 7-bit chunks from consecutive buffer bytes
 * with continuation-bit flags, reconstructing the unsigned value.
 *
 * @param[in]  buffer      Input byte buffer.
 * @param[in]  buffer_size Size of the input buffer.
 * @param[out] value       Pointer to store the decoded unsigned value.
 * @param[out] bytes_read  Pointer to store the number of bytes consumed.
 * @warning Returns SI32_ERROR_TRUNCATED if buffer ends before the terminating byte.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_TRUNCATED.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_006}
 */
si32_error_t si32_ser_varint_decode_u32_f(const si32_u8_t* const buffer, const si32_t buffer_size, si32_t* const value,
                                          si32_t* const bytes_read);

/**
 * @brief Decode a variable-length signed integer from a byte buffer.
 *
 * Decodes a LEB128-encoded unsigned integer via
 * si32_ser_varint_decode_u32_f, then applies ZigZag decoding
 * to recover the original signed value.
 *
 * @param[in]  buffer      Input byte buffer.
 * @param[in]  buffer_size Size of the input buffer.
 * @param[out] value       Pointer to store the decoded signed value.
 * @param[out] bytes_read  Pointer to store the number of bytes consumed.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_TRUNCATED.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_007}
 */
si32_error_t si32_ser_varint_decode_si32_f(const si32_u8_t* const buffer, const si32_t buffer_size, si32_t* const value,
                                           si32_t* const bytes_read);

/**
 * @brief Extract a field of arbitrary bit width from a bitstream.
 *
 * Iterates through each bit to extract a variable-width field (1-32 bits)
 * from a byte buffer using bit-level indexing in MSB-first order.
 *
 * @param[in]  data       Byte array containing the bitstream.
 * @param[in]  bit_count  Total number of bits in the stream.
 * @param[in]  bit_offset Bit offset of the field to extract.
 * @param[in]  width      Width of the field in bits (1..32).
 * @param[out] result     Pointer to store the extracted field value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_008}
 */
si32_error_t si32_ser_bitstream_get_f(const si32_u8_t* const data, const si32_t bit_count, const si32_t bit_offset,
                                      const si32_t width, si32_t* const result);

/**
 * @brief Write a field of arbitrary bit width into a bitstream.
 *
 * Writes individual bits from a value into a byte buffer using bit-level
 * indexing (byte offset via bit_offset >> 3). Only the low @p width
 * bits of @p value are used.
 *
 * @param[in,out] data       Byte array containing the bitstream.
 * @param[in]     bit_count  Total number of bits in the stream.
 * @param[in]     bit_offset Bit offset at which to write the field.
 * @param[in]     width      Width of the field in bits (1..32).
 * @param[in]     value      Value to write (only low 'width' bits used).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_009}
 */
si32_error_t si32_ser_bitstream_put_f(si32_u8_t* const data, const si32_t bit_count, const si32_t bit_offset,
                                      const si32_t width, const si32_t value);

/**
 * @brief Read a 32-bit unsigned value from a byte buffer in big-endian order.
 *
 * Assembles four consecutive bytes starting at the given offset into a 32-bit
 * integer, interpreting them in big-endian (network) byte order.
 *
 * @param[in]  data   Byte buffer (at least offset + 4 bytes).
 * @param[in]  offset Byte offset into the buffer.
 * @param[out] result Pointer to store the decoded value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_010}
 */
si32_error_t si32_ser_packed_u32_get_be_f(const si32_u8_t* const data, const si32_t offset, si32_t* const result);

/**
 * @brief Write a 32-bit unsigned value to a byte buffer in big-endian order.
 *
 * Stores a 32-bit integer into four consecutive bytes starting at the given
 * offset, writing in big-endian (network) byte order.
 *
 * @param[in,out] data   Byte buffer (at least offset + 4 bytes).
 * @param[in]     offset Byte offset into the buffer.
 * @param[in]     value  Value to write.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_011}
 */
si32_error_t si32_ser_packed_u32_put_be_f(si32_u8_t* const data, const si32_t offset, const si32_t value);

/**
 * @brief Parse the next TLV entry from a buffer.
 *
 * Reads the first two bytes as type and length, computes the value offset
 * and next entry offset, and validates that the entry fits within the buffer.
 *
 * @param[in]  buffer        TLV-encoded byte buffer.
 * @param[in]  buffer_size   Size of the buffer in bytes.
 * @param[in]  offset        Current TLV offset.
 * @param[out] type          Pointer to store entry type.
 * @param[out] length        Pointer to store entry length.
 * @param[out] value_offset  Pointer to store start of the value payload.
 * @param[out] next_offset   Pointer to store offset of the next TLV entry.
 * @warning Returns SI32_ERROR_TRUNCATED if buffer is too short for the entry.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_TRUNCATED.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_012}
 */
si32_error_t si32_ser_tlv_next_f(const si32_u8_t* const buffer, const si32_t buffer_size, const si32_t offset,
                                 si32_t* const type, si32_t* const length, si32_t* const value_offset,
                                 si32_t* const next_offset);

/**
 * @brief Skip a TLV entry without decoding its payload.
 *
 * Delegates to si32_ser_tlv_next_f and returns only the offset of the
 * next entry, discarding type and length.
 *
 * @param[in]  buffer       TLV-encoded byte buffer.
 * @param[in]  buffer_size  Size of the buffer in bytes.
 * @param[in]  offset       Current TLV offset.
 * @param[out] next_offset  Pointer to store offset of the next TLV entry.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_TRUNCATED.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_013}
 */
si32_error_t si32_ser_tlv_skip_f(const si32_u8_t* const buffer, const si32_t buffer_size, const si32_t offset,
                                 si32_t* const next_offset);

/**
 * @brief Align a bit offset upward to the next multiple of @p align_bits.
 *
 * If bit_offset is already aligned, returns it unchanged; otherwise
 * adds the remainder needed to reach the next boundary.
 *
 * @param[in]  bit_offset  Current bit offset.
 * @param[in]  align_bits  Alignment in bits (must be > 0).
 * @param[out] result      Pointer to store aligned bit offset.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_014}
 */
si32_error_t si32_ser_bitstream_align_up_f(const si32_t bit_offset, const si32_t align_bits, si32_t* const result);

/**
 * @brief Extract a packed field with optional sign extension.
 *
 * Extracts a field via si32_ser_bitstream_get_f, then conditionally
 * applies sign extension if @p is_signed is true and the MSB of the
 * field is set.
 *
 * @param[in]  data        Source bitstream data.
 * @param[in]  bit_count   Total valid bit count.
 * @param[in]  bit_offset  Field start offset.
 * @param[in]  width       Field width in bits.
 * @param[in]  is_signed   Whether to sign-extend the extracted field.
 * @param[out] result      Pointer to store field value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_015}
 */
si32_error_t si32_ser_packed_field_get_f(const si32_u8_t* const data, const si32_t bit_count, const si32_t bit_offset,
                                         const si32_t width, const si32_bool_t is_signed, si32_t* const result);

/**
 * @brief Write a packed field into a bitstream.
 *
 * Delegates directly to si32_ser_bitstream_put_f.
 *
 * @param[in,out] data        Destination bitstream data.
 * @param[in]     bit_count   Total valid bit count.
 * @param[in]     bit_offset  Field start offset.
 * @param[in]     width       Field width in bits.
 * @param[in]     value       Value to write.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_016}
 */
si32_error_t si32_ser_packed_field_put_f(si32_u8_t* const data, const si32_t bit_count, const si32_t bit_offset,
                                         const si32_t width, const si32_t value);

/**
 * @brief Decode a varint and enforce an application-specific upper bound.
 *
 * Decodes a LEB128-encoded varint via si32_ser_varint_decode_u32_f,
 * then returns SI32_ERROR_OUT_OF_RANGE if the decoded value exceeds
 * @p max_value.
 *
 * @param[in]  buffer       Input byte buffer.
 * @param[in]  buffer_size  Size of the input buffer.
 * @param[in]  max_value    Maximum accepted decoded value.
 * @param[out] value        Pointer to store decoded value.
 * @param[out] bytes_read   Pointer to store bytes consumed.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_OVERFLOW, SI32_ERROR_TRUNCATED.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On success, *value <= max_value.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_017}
 */
si32_error_t si32_ser_varint_decode_bounded_f(const si32_u8_t* const buffer, const si32_t buffer_size,
                                              const si32_t max_value, si32_t* const value, si32_t* const bytes_read);

/**
 * @brief Update a rolling checksum when one byte leaves and one byte enters.
 *
 * Computes old_checksum - old_byte + new_byte for sliding-window
 * checksum maintenance.
 *
 * @param[in]  old_checksum  Previous checksum value.
 * @param[in]  old_byte      Byte leaving the window.
 * @param[in]  new_byte      Byte entering the window.
 * @param[out] result        Pointer to store updated checksum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_018}
 */
si32_error_t si32_ser_checksum_window_update_f(const si32_t old_checksum, const si32_u8_t old_byte,
                                               const si32_u8_t new_byte, si32_t* const result);

/**
 * @brief Encode a 32-bit value into four bytes, little-endian.
 *
 * Writes @p value to @p buf[0..3] in little-endian byte order.
 * The function does not require @p buf to be aligned.
 *
 * @param[in]  value  32-bit value to encode.
 * @param[out] buf    Output buffer of at least 4 bytes.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_019}
 */
si32_error_t si32_ser_le32_encode_f(const si32_t value, si32_u8_t* const buf);

/**
 * @brief Decode a 32-bit value from four bytes, little-endian.
 *
 * Reads four bytes from @p buf in little-endian order and returns the
 * reconstructed signed 32-bit value.  No alignment requirement on @p buf.
 *
 * @param[in]  buf    Input buffer of at least 4 bytes.
 * @param[out] result Pointer to store the decoded value.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_020}
 */
si32_error_t si32_ser_le32_decode_f(const si32_u8_t* const buf, si32_t* const result);

/**
 * @brief Encode a 16-bit value into two bytes, little-endian.
 *
 * @param[in]  value  Value to encode (low 16 bits used).
 * @param[out] buf    Output buffer of at least 2 bytes.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_021}
 */
si32_error_t si32_ser_le16_encode_f(const si32_t value, si32_u8_t* const buf);

/**
 * @brief Decode a 16-bit value from two bytes, little-endian.
 *
 * @param[in]  buf    Input buffer of at least 2 bytes.
 * @param[out] result Pointer to store the decoded value (zero-extended to 32 bits).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_022}
 */
si32_error_t si32_ser_le16_decode_f(const si32_u8_t* const buf, si32_t* const result);

/**
 * @brief Compute a simple additive byte checksum over a buffer.
 *
 * Accumulates all bytes in @p buf[0..length-1] modulo 256.  Suitable as a
 * lightweight integrity check for compact serialised structs when CRC is not
 * required.
 *
 * @param[in]  buf     Pointer to the byte buffer.
 * @param[in]  length  Number of bytes (must be > 0).
 * @param[out] result  Pointer to store the 8-bit additive checksum (0-255).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(n) where n is the input count/size.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SER_023}
 */
si32_error_t si32_ser_additive_checksum_f(const si32_u8_t* const buf, const si32_t length, si32_t* const result);

/** @} */

#endif /* SI32_SERIALIZATION_H */
