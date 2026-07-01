// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_e2e.h
 * @brief AUTOSAR End-to-End (E2E) data protection building blocks:
 *        sequence counters, CRC-8/CRC-16 steps, Profile 1/2/4/5 header
 *        packing, and supervisor state-machine transitions.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Single-step building blocks for AUTOSAR End-to-End (E2E) data
 * protection profiles.  This header provides operations to:
 *
 *  - advance and validate alive/sequence counters with modular wrapping;
 *  - compute CRC-8 (0x1D polynomial) and CRC-16 update steps;
 *  - compute DataID nibbles for Profile 1 CRC seeding;
 *  - pack and unpack Profile 4 and Profile 5 header words/bytes;
 *  - step the E2E supervisor state machine (INIT/VALID/INVALID);
 *  - aggregate per-message check results into a single pass/fail flag;
 *  - validate counter delta against a configurable maximum;
 *  - reset receiver state to the INIT condition.
 *
 * Each function performs exactly one step of the E2E protocol; the
 * caller composes them into complete Profile 1/2/4/5 protection and
 * checking workflows.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_E2E_H
#define SI32_E2E_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup e2e AUTOSAR E2E Data Protection
 *  @brief End-to-End protection building blocks per AUTOSAR E2E Protocol
 *         Specification (PRS-E2EProtocol), targeting ISO 26262 ASIL D.
 *
 *  These helpers implement the arithmetic kernels used by E2E supervisors
 *  (Profiles 1, 4, and 5).  They are intentionally stateless -- state
 *  variables (counter, state machine word) are passed and returned by value
 *  or via pointers so that higher-level code can choose where to locate them.
 *
 *  E2E supervisor state encoding (used by si32_e2e_state_step_f):
 *  - 0 -- INIT       : protection not yet established
 *  - 1 -- VALID      : data consistent and counter progressing
 *  - 2 -- INVALID    : data failure detected (exceeded max errors)
 *  - 3 -- NO_DATA    : no new data received
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_integrity.h
 *  @see si32_error_coding.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                | Effect                    | Detection                    | Mitigation                     |
 *  |-----------------------------|---------------------------|------------------------------|--------------------------------|
 *  | Counter jump (lost message) | Gap in sequence counter   | Delta > max_delta_counter    | State transitions to INVALID   |
 *  | CRC mismatch                | Data corrupted in transit | CRC verification fails       | Caller rejects data            |
 *  | Counter wrap-around         | Ambiguous sequence        | Modular arithmetic bounds    | Profile window check           |
 *  | State stuck in NO_DATA      | Liveness failure          | Timeout at application level | Supervisor escalation          |
 *  | NULL pointer passed         | No computation performed  | NULL check at entry          | Return SI32_ERROR_NULL_POINTER |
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
 *  - CHAR_BIT == 8; type widths match stdint.h definitions.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/** @brief E2E supervisor state: protection not yet established. */
#define SI32_E2E_STATE_INIT (0)
/** @brief E2E supervisor state: data is consistent, counter progressing. */
#define SI32_E2E_STATE_VALID (1)
/** @brief E2E supervisor state: too many consecutive check failures. */
#define SI32_E2E_STATE_INVALID (2)
/** @brief E2E supervisor state: no new data received this cycle. */
#define SI32_E2E_STATE_NO_DATA (3)

/* --- Sequence counter helpers -------------------------------------------- */

/**
 * @brief Advance an E2E alive/sequence counter by one step, modulo @p modulus.
 *
 * Computes (counter + 1) % modulus.
 *
 * @param[in]  counter  Current counter value (must be in [0, modulus)).
 * @param[in]  modulus  Counter wrap-around modulus; must be > 0, else
 *                       SI32_ERROR_DOMAIN is returned.
 * @param[out] result   Pointer to store the incremented counter; must not be
 *                       SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (modulus <= 0).
 * @post On success, *result contains (counter + 1) % modulus.
 * @post On any error return, *result is unchanged.
 * @req{E2E_001}
 */
si32_error_t si32_e2e_counter_next_f(const si32_t counter, const si32_t modulus, si32_t* const result);

/**
 * @brief Validate that a received counter has advanced by an acceptable delta.
 *
 * The forward modular delta from @p prev to @p curr is computed and checked
 * against [1, @p max_delta].  A delta of 0 indicates a duplicate; a delta
 * above @p max_delta indicates lost frames beyond the configured tolerance.
 *
 * @param[in] prev      Previously accepted counter value.
 * @param[in] curr      Newly received counter value.
 * @param[in] modulus   Counter modulus (must be > 0).
 * @param[in] max_delta Maximum acceptable forward delta (must be >= 1).
 * @return SI32_TRUE if the delta is in [1, max_delta], SI32_FALSE otherwise.
 * @req{E2E_002}
 */
SI32_ATTR_CONST si32_bool_t si32_e2e_counter_delta_ok_f(const si32_t prev, const si32_t curr, const si32_t modulus,
                                                        const si32_t max_delta);

/* --- CRC helper (AUTOSAR CRC-8, 0x1D polynomial) ------------------------- */

/**
 * @brief Single-byte CRC-8 update using the AUTOSAR 0x1D polynomial.
 *
 * Table-driven CRC-8 step.  This is the CRC-8 variant
 * mandated by AUTOSAR for E2E Profiles 1, 2, 4a, and 5.
 *
 * @param[in] crc  Current CRC state (initial: 0xFF; low 8 bits used).
 * @param[in] byte Input data byte.
 * @return Updated CRC state (value in [0, 255]).
 * @req{E2E_013}
 */
SI32_ATTR_CONST si32_t si32_e2e_crc8_autosar_step_f(const si32_t crc, const si32_u8_t byte);

/* --- E2E Profile 1 helpers ----------------------------------------------- */

/**
 * @brief Compute the DataID nibble for E2E Profile 1 CRC input.
 *
 * Per AUTOSAR PRS-E2EProtocol, the counter selects the high or low nibble
 * of the DataID to include in the CRC byte sequence.
 *
 * @param[in]  data_id  16-bit DataID (low 16 bits used).
 * @param[in]  counter  Alive counter value (even -> high byte bits [11:8],
 *                       odd -> low byte bits [3:0] of the DataID).
 * @param[out] result   Pointer to store the selected DataID nibble (0x00..0x0F);
 *                       must not be SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the selected DataID nibble.
 * @post On any error return, *result is unchanged.
 * @req{E2E_003}
 */
si32_error_t si32_e2e_p1_data_id_nibble_f(const si32_t data_id, const si32_t counter, si32_t* const result);

/* --- E2E Profile 4 helpers ----------------------------------------------- */

/**
 * @brief Pack an E2E Profile 4 header into a 32-bit word.
 *
 * Profile 4 header layout (MSB first):
 *   bits 16-31 : Length (number of bytes in the protected PDU)
 *   bits 8-15  : Counter (0..255)
 *   bits 0-7   : DataID (low byte)
 *
 * @param[in]  length   PDU length in bytes (0..65535).
 * @param[in]  counter  Counter value (0..255).
 * @param[in]  data_id  DataID (low 8 bits stored in bits 0-7).
 *
 * @param[out] result   Pointer to store the packed header word; must not be
 *                       SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the packed Profile 4 header word.
 * @post On any error return, *result is unchanged.
 * @req{E2E_004}
 */
si32_error_t si32_e2e_p4_header_pack_f(const si32_t length, const si32_t counter, const si32_t data_id,
                                       si32_t* const result);

/**
 * @brief Unpack an E2E Profile 4 header from a 32-bit word.
 *
 * Extracts the length (bits [31:16]), counter (bits [15:8]), and DataID
 * (bits [7:0]) fields from a packed header word.
 *
 * @param[in]  word     Packed header word (as produced by si32_e2e_p4_header_pack_f).
 * @param[out] length   Pointer to store the extracted PDU length; must not be
 *                       SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] counter  Pointer to store the extracted counter value; must not be
 *                       SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] data_id  Pointer to store the extracted DataID field; must not be
 *                       SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *length, *counter, and *data_id contain the extracted fields.
 * @post On any error return, *length, *counter, and *data_id are unchanged.
 * @req{E2E_005}
 */
si32_error_t si32_e2e_p4_header_unpack_f(const si32_t word, si32_t* const length, si32_t* const counter,
                                         si32_t* const data_id);

/* --- E2E Profile 5 helpers ----------------------------------------------- */

/**
 * @brief Pack an E2E Profile 5 header byte.
 *
 * Profile 5 uses a single byte: high nibble = 4-bit counter, low nibble = CRC-4.
 *
 * @param[in]  counter  4-bit counter (0..15).
 * @param[in]  crc4     4-bit CRC (0..15).
 * @param[out] result   Pointer to store the packed header byte (low 8 bits);
 *                       must not be SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the packed Profile 5 header byte.
 * @post On any error return, *result is unchanged.
 * @req{E2E_006}
 */
si32_error_t si32_e2e_p5_header_pack_f(const si32_t counter, const si32_t crc4, si32_t* const result);

/**
 * @brief Unpack an E2E Profile 5 header byte.
 *
 * Extracts the 4-bit counter (high nibble) and 4-bit CRC (low nibble)
 * from a packed header byte.
 *
 * @param[in]  byte     Packed header byte (low 8 bits used).
 * @param[out] counter  Pointer to store the extracted 4-bit counter; must not
 *                       be SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] crc4     Pointer to store the extracted 4-bit CRC; must not be
 *                       SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *counter and *crc4 contain the extracted fields.
 * @post On any error return, *counter and *crc4 are unchanged.
 * @req{E2E_007}
 */
si32_error_t si32_e2e_p5_header_unpack_f(const si32_t byte, si32_t* const counter, si32_t* const crc4);

/* --- E2E supervisor state machine ---------------------------------------- */

/**
 * @brief Advance the E2E supervisor state machine by one reception cycle.
 *
 * Implements the state transitions of the E2E supervisor as specified in
 * AUTOSAR PRS-E2EProtocol:
 *
 *   INIT    -> VALID   : first cycle with a passing check result.
 *   VALID   -> INVALID : @p consecutive_errors exceeds @p max_error_count.
 *   VALID   -> VALID   : check passed (resets error counter).
 *   INVALID -> INVALID : once tripped, remains INVALID until explicit reset
 *                        (not handled here -- caller reinitializes state to INIT).
 *   Any     -> NO_DATA : @p data_available is SI32_FALSE.
 *
 * @param[in]  state              Current state (SI32_E2E_STATE_*).
 * @param[in]  data_available     SI32_TRUE if new data was received this cycle.
 * @param[in]  check_ok           SI32_TRUE if CRC and counter checks passed.
 * @param[in]  max_error_count    Maximum consecutive errors before INVALID.
 * @param[in,out] error_count     Pointer to consecutive-error counter.  Reset
 *                                to 0 on a successful reception; incremented on
 *                                each failed check; must not be SI32_NULL_PTR,
 *                                else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] result             Pointer to store the next state; must not be
 *                                SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains a SI32_E2E_STATE_* value.
 * @post On any error return, *result and *error_count are unchanged.
 * @req{E2E_008}
 */
si32_error_t si32_e2e_state_step_f(const si32_t state, const si32_bool_t data_available, const si32_bool_t check_ok,
                                   const si32_t max_error_count, si32_t* const error_count, si32_t* const result);

/**
 * @brief Aggregate individual E2E check results into a single pass/fail flag.
 *
 * All three sub-checks (CRC, counter, length) must be true for a successful
 * E2E check.  This function avoids short-circuit evaluation to prevent
 * timing side-channels.
 *
 * @param[in] crc_ok     SI32_TRUE if the CRC matched.
 * @param[in] counter_ok SI32_TRUE if the counter delta was acceptable.
 * @param[in] length_ok  SI32_TRUE if the PDU length matched the expected value.
 * @return SI32_TRUE only if all three inputs are SI32_TRUE.
 * @req{E2E_009}
 */
SI32_ATTR_CONST si32_bool_t si32_e2e_check_f(const si32_bool_t crc_ok, const si32_bool_t counter_ok,
                                             const si32_bool_t length_ok);

/**
 * @brief Compute the AUTOSAR E2E CRC-8 seed from two Data ID bytes.
 *
 * AUTOSAR E2E Profiles 4 and 5 require CRC-8 coverage to include the
 * Data ID.  The seed is derived by XOR-accumulating the low and high
 * Data ID bytes according to the profile specification.
 *
 * @param[in] data_id_low   Low byte of the E2E Data ID (bits [7:0]).
 * @param[in] data_id_high  High byte of the E2E Data ID (bits [15:8]).
 * @return Computed CRC-8 seed (value in [0, 255]).
 * @req{E2E_016}
 */
SI32_ATTR_CONST si32_t si32_e2e_crc8_init_f(const si32_t data_id_low, const si32_t data_id_high);

/**
 * @brief Advance an AUTOSAR E2E CRC-8 accumulator over one data byte.
 *
 * Implements the standard CRC-8/SAE-J1850 (polynomial 0x1D, initial value
 * from the seed) step used by AUTOSAR E2E Profiles 1, 4, and 5.
 *
 * @param[in] crc   Current CRC-8 accumulator value (0..255).
 * @param[in] byte  Data byte to process (low 8 bits used).
 * @return Updated CRC-8 accumulator value (value in [0, 255]).
 * @req{E2E_018}
 */
SI32_ATTR_CONST si32_t si32_e2e_crc8_byte_step_f(const si32_t crc, const si32_u8_t byte);

/**
 * @brief Validate that the observed counter delta is within the allowed maximum.
 *
 * AUTOSAR E2E allows up to MaxDelta consecutive lost frames.  A negative delta
 * is physically impossible for a monotonically incrementing sequence counter
 * and is unconditionally rejected regardless of @p max_delta.  A delta larger
 * than @p max_delta indicates too many frames were dropped and the receiver
 * state machine shall move to ERROR.
 *
 * @param[in] delta      Observed forward counter delta.
 * @param[in] max_delta  Maximum permitted delta as configured per profile.
 * @return SI32_TRUE if delta <= max_delta, SI32_FALSE if delta > max_delta.
 * @req{E2E_010}
 */
SI32_ATTR_CONST si32_bool_t si32_e2e_max_delta_ok_f(const si32_t delta, const si32_t max_delta);

/**
 * @brief Reset an E2E receiver state variable to the INIT state.
 *
 * Returns the numeric value representing E2E state INIT (0) via @p result.
 * Encapsulates the magic constant so callers do not embed raw literals.
 *
 * @param[out] result  Pointer to store the INIT state value; must not be
 *                      SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains SI32_E2E_STATE_INIT.
 * @post On any error return, *result is unchanged.
 * @req{E2E_011}
 */
si32_error_t si32_e2e_state_reset_f(si32_t* const result);

/**
 * @brief Advance an AUTOSAR E2E Profile 2 CRC-16 accumulator over one byte.
 *
 * Profile 2 uses CRC-16/CCITT-FALSE (polynomial 0x1021, initial value 0xFFFF).
 * This function performs one byte step of that CRC.
 *
 * @param[in] crc   Current CRC-16 accumulator value (0..65535).
 * @param[in] byte  Data byte to process (low 8 bits used).
 * @return Updated CRC-16 accumulator value (value in [0, 65535]).
 * @req{E2E_019}
 */
SI32_ATTR_CONST si32_t si32_e2e_p2_crc16_step_f(const si32_t crc, const si32_u8_t byte);

/** @} */

#endif /* SI32_E2E_H */
