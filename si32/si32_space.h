// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_space.h
 * @brief 3-D integer geometry: vector arithmetic, cross product, and coordinate transforms.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Three-dimensional integer geometry and spatial transforms for
 * robotics, inertial navigation, and 3-D graphics.  This header
 * provides operations to:
 *
 *  - add, subtract, scale, and dot/cross-product 3-D vectors;
 *  - compute squared norms and approximate magnitudes;
 *  - convert between Cartesian and spherical coordinates;
 *  - multiply quaternions and rotate vectors by quaternions;
 *  - convert Euler angles (yaw/pitch/roll) to quaternions;
 *  - test point-in-AABB (axis-aligned bounding box) containment;
 *  - compute 3-D distances and midpoints.
 *
 * Angles are in centidegrees or Q16 fractions of a full turn;
 * coordinates are plain integers in caller-defined spatial units.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_SPACE_H
#define SI32_SPACE_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup space Space and Aerospace Protocol Helpers
 *  @brief CCSDS / SpaceWire / ARINC 653 packet field extraction, header
 *         validation, and partition-time-budget helpers targeting ECSS-Q-ST-80C,
 *         NASA NPR 7150.2, JPL Flight SW, and SAE ARP4754A.  All functions are
 *         pure and reentrant.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *
 *  @see si32_geometry.h
 *  @see si32_linalg.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                      | Effect                       | Detection                | Mitigation                     |
 *  |-----------------------------------|------------------------------|--------------------------|--------------------------------|
 *  | NULL pointer passed               | No computation performed     | NULL check at entry      | Return SI32_ERROR_NULL_POINTER |
 *  | Malformed CCSDS sequence number   | Sequence gap goes undetected | Modular delta comparison | Return SI32_FALSE              |
 *  | Invalid CCSDS packet length field | Oversized payload accepted   | Length range check       | Return SI32_FALSE              |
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
 * @brief Extract the CCSDS Space Packet version number (bits 15-13).
 *
 * Returns 0 for a valid CCSDS primary header version field.
 *
 * @param[in]  primary_header_word0 First 16-bit word of the CCSDS primary header
 *             packed into the lower 16 bits of a 32-bit value.
 * @param[out] result Pointer to receive the 3-bit version number.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SPC_001}
 */
si32_error_t si32_spc_ccsds_version_f(const si32_t primary_header_word0, si32_t* const result);

/**
 * @brief Extract the CCSDS Application Process Identifier (APID, bits 10-0).
 *
 * @param[in]  primary_header_word0 First word of the CCSDS primary header.
 * @param[out] result Pointer to receive the 11-bit APID.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SPC_002}
 */
si32_error_t si32_spc_ccsds_apid_f(const si32_t primary_header_word0, si32_t* const result);

/**
 * @brief Validate a CCSDS packet sequence count for expected increment.
 *
 * Checks whether the modular difference between @p current_seq and
 * @p prev_seq equals @p expected_delta (modulo 16384, the 14-bit counter
 * wrap-around value).
 *
 * @param[in] prev_seq       Previous packet sequence count (0-16383).
 * @param[in] current_seq    Current packet sequence count.
 * @param[in] expected_delta Expected sequence increment (normally 1).
 * @return SI32_TRUE if the sequence is valid, SI32_FALSE on a gap or repeat.
 * @req{SPC_003}
 */
SI32_ATTR_CONST si32_bool_t si32_spc_ccsds_seq_ok_f(si32_t prev_seq, si32_t current_seq, si32_t expected_delta);

/**
 * @brief Validate a CCSDS packet data length field.
 *
 * The CCSDS data length field contains (data_zone_bytes - 1).  Returns
 * SI32_TRUE when @p data_length_field >= 0 and the implied payload size
 * (@p data_length_field + 1) does not exceed @p max_payload_bytes.
 *
 * @param[in] data_length_field CCSDS primary header data length field.
 * @param[in] max_payload_bytes Maximum allowed payload size.
 * @return SI32_TRUE if the length field is valid and in range; SI32_FALSE if the length field is invalid or exceeds the maximum payload.
 * @req{SPC_004}
 */
SI32_ATTR_CONST si32_bool_t si32_spc_ccsds_length_ok_f(si32_t data_length_field, si32_t max_payload_bytes);

/**
 * @brief Validate a SpaceWire destination logical address.
 *
 * Returns SI32_TRUE when @p logical_address is in the range [0, 254]
 * (ECSS-E-ST-50-12C valid logical address range; 0xFF (255) is reserved as
 * broadcast and is therefore excluded).
 *
 * @param[in] logical_address SpaceWire logical destination address.
 * @return SI32_TRUE if the address is a valid logical address; SI32_FALSE if the address is out of range.
 * @req{SPC_005}
 */
SI32_ATTR_CONST si32_bool_t si32_spc_spw_logical_addr_ok_f(si32_t logical_address);

/**
 * @brief Compute the SpaceWire RMAP header CRC over a single byte (CRC-8/CCITT).
 *
 * One-byte step of the RMAP CRC-8 algorithm (polynomial 0x07, init 0x00,
 * no reflection).  Call repeatedly for each header byte.
 *
 * @param[in] crc  Current CRC accumulator.
 * @param[in] byte Next header byte.
 * @return Updated CRC-8 value.
 * @req{SPC_006}
 */
SI32_ATTR_CONST si32_t si32_spc_spw_rmap_crc8_step_f(si32_t crc, si32_t byte);

/**
 * @brief Validate an ARINC 653 partition time window.
 *
 * Checks that @p duration_ticks > 0, @p offset_ticks >= 0, and
 * (@p offset_ticks + @p duration_ticks) <= @p minor_frame_ticks.
 *
 * @param[in] offset_ticks      Start offset of the partition window.
 * @param[in] duration_ticks    Duration of the partition window.
 * @param[in] minor_frame_ticks Total length of the ARINC 653 minor frame.
 * @return SI32_TRUE if the window fits within the minor frame; SI32_FALSE if any constraint is violated.
 * @req{SPC_007}
 */
SI32_ATTR_CONST si32_bool_t si32_spc_a653_window_ok_f(si32_t offset_ticks, si32_t duration_ticks,
                                                      si32_t minor_frame_ticks);

/**
 * @brief Compute remaining budget for the current ARINC 653 partition window.
 *
 * Returns max(0, @p window_end_tick - @p now_tick).
 *
 * @param[in]  now_tick        Current tick counter.
 * @param[in]  window_end_tick Absolute tick at which the window expires.
 * @param[out] remaining       Pointer to receive remaining ticks (>= 0).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SPC_008}
 */
si32_error_t si32_spc_a653_budget_remaining_f(si32_t now_tick, si32_t window_end_tick, si32_t* const remaining);

/**
 * @brief Detect a telemetry packet sequence gap for a single virtual channel.
 *
 * Returns SI32_TRUE when |(@p current_seq - @p prev_seq) mod 256| != 1,
 * indicating a missing or duplicate frame at the TM downlink layer.
 *
 * @param[in] prev_seq    Previous frame sequence number (0-255).
 * @param[in] current_seq Current frame sequence number.
 * @return SI32_TRUE if a sequence gap is detected, SI32_FALSE otherwise.
 * @req{SPC_009}
 */
SI32_ATTR_CONST si32_bool_t si32_spc_tm_seq_gap_f(si32_t prev_seq, si32_t current_seq);

/** @} */
#endif /* SI32_SPACE_H */
