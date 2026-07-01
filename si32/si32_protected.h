// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_protected.h
 * @brief Complemented-pair and multi-copy protected variable storage.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Fault-tolerant variable protection patterns for ISO 26262 ASIL D
 * systems that must detect single-bit memory corruption in RAM.  This
 * header provides operations to:
 *
 *  - store a value together with its bitwise complement (complemented pair);
 *  - validate complemented-pair integrity at read-time;
 *  - store and compare N-copy redundant variables;
 *  - compute XOR-fold checksums over (value, data-ID) tuples;
 *  - encode data-IDs into protection words for spatial diversity;
 *  - detect asymmetric multi-bit corruption via N-version comparison.
 *
 * Protected variables occupy 2x or Nx the storage of the raw value;
 * the additional cost provides hardware-fault coverage required by
 * ISO 26262 ASIL D and IEC 61508 SIL 3/4.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_PROTECTED_H
#define SI32_PROTECTED_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup protected Encoded and Protected Variable Primitives
 *  @brief Complemented-pair and multi-copy storage primitives for ISO 26262
 *         ASIL D safety-critical variables.  All operations are pure and
 *         reentrant; no dynamic allocation is used.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_access.h
 *  @see si32_integrity.h
 *  @see si32_redundancy.h  Redundancy voting, sensor cross-checking, and confidence-based.
 *  @see si32_tmr.h  Triple Modular Redundancy (TMR) bit-level encoding, decoding,.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode             | Effect                       | Detection                              | Mitigation                                  |
 *  |--------------------------|------------------------------|----------------------------------------|---------------------------------------------|
 *  | Bit-flip in stored value | Corrupted data read back     | XOR complement mismatch                | Return SI32_ERROR_DOMAIN on integrity check |
 *  | Bit-flip in complement   | Silent complement corruption | Complement verify detects on next read | Caller shall check return code              |
 *  | NULL pointer passed      | No write performed           | NULL check at entry                    | Return SI32_ERROR_NULL_POINTER              |
 *  | Uninitialized pair read  | Indeterminate complement     | Integrity check fails                  | Return SI32_ERROR_DOMAIN                    |
 *
 *  @par Safety Qualification
 *  This module is designed for deployment at the highest safety integrity
 *  levels: DO-178C DAL A, ISO 26262 ASIL D, EN 50128 SIL 4, ECSS Cat A,
 *  and NASA Class A.  All functions are deterministic, stateless, and free
 *  of implementation-defined behavior.
 *  @par Environmental Assumptions
 *  - Integer width: CHAR_BIT == 8.
 *  - Architecture: 32-bit minimum word size, two's complement signed integers.
 *  - Endianness: Endian-neutral (no byte-order dependency).
 *  - Compiler: ISO C99 conformant; no extensions required.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Write a protected complemented-pair variable.
 *
 * Stores @p value in *value_out and its bitwise complement in *complement_out.
 * This allows subsequent integrity verification without a separate checksum.
 *
 * @param[in]  value         Value to store.
 * @param[out] value_out     Pointer to the primary copy.
 * @param[out] complement_out Pointer to the complemented copy.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PROT_001}
 */
si32_error_t si32_prot_pair_write_f(si32_t value, si32_t* const value_out, si32_t* const complement_out);

/**
 * @brief Verify and read a complemented-pair protected variable.
 *
 * Checks that *complement == ~(*value_stored).  Returns SI32_SUCCESS and
 * writes to *result only when the check passes; returns
 * SI32_ERROR_DOMAIN on mismatch (indicating corruption).
 *
 * @param[in]  value_stored   Pointer to the primary copy.
 * @param[in]  complement     Pointer to the complemented copy.
 * @param[out] result         Pointer to receive the verified value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre (*value_stored ^ *complement) == 0xFFFFFFFFU (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PROT_002}
 */
si32_error_t si32_prot_pair_read_f(const si32_t* const value_stored, const si32_t* const complement,
                                   si32_t* const result);

/**
 * @brief Test a complemented-pair variable for integrity without reading.
 *
 * Returns SI32_TRUE when *complement == ~(*value_stored).  Does not write
 * the value; safe for use inside assertion and monitor paths.
 *
 * @param[in] value_stored Pointer to the primary copy.
 * @param[in] complement   Pointer to the complemented copy.
 * @pre value_stored != SI32_NULL_PTR and complement != SI32_NULL_PTR.
 * @note Undefined behavior if either pointer is NULL; no runtime check is
 *       possible (ATTR_PURE function has no error return).
 * @return SI32_TRUE if integrity holds, SI32_FALSE on mismatch.
 * @req{PROT_003}
 */
SI32_ATTR_PURE si32_bool_t si32_prot_pair_ok_f(const si32_t* const value_stored, const si32_t* const complement);

/**
 * @brief Write a triple-copy protected variable (primary + two redundant copies).
 *
 * Stores @p value in all three output locations so that a 2oo3 majority read
 * can later recover the value even if one copy is corrupted.
 *
 * @param[in]  value   Value to store.
 * @param[out] copy0   Pointer to copy 0.
 * @param[out] copy1   Pointer to copy 1.
 * @param[out] copy2   Pointer to copy 2.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PROT_004}
 */
si32_error_t si32_prot_triple_write_f(si32_t value, si32_t* const copy0, si32_t* const copy1, si32_t* const copy2);

/**
 * @brief 2-out-of-3 majority read of a triple-copy protected variable.
 *
 * Selects the majority value among three stored copies and writes it to
 * *result.  Returns SI32_ERROR_DOMAIN if all three copies disagree beyond
 * tolerance (no majority).
 *
 * @param[in]  copy0   Pointer to copy 0.
 * @param[in]  copy1   Pointer to copy 1.
 * @param[in]  copy2   Pointer to copy 2.
 * @param[out] result  Pointer to receive the majority value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PROT_005}
 */
si32_error_t si32_prot_triple_read_f(const si32_t* const copy0, const si32_t* const copy1, const si32_t* const copy2,
                                     si32_t* const result);

/**
 * @brief Compute a simple checksum for an encoded variable word.
 *
 * Returns an XOR-fold checksum of @p value (folded 16->8->4 bits, then
 * XORed with salt 0xA5) suitable for storing alongside safety-critical
 * words when a full complement pair is not possible.
 *
 * @param[in] value Source value.
 * @return XOR-fold checksum word.
 * @req{PROT_006}
 */
SI32_ATTR_CONST si32_t si32_prot_checksum_f(si32_t value);

/**
 * @brief Verify a value against a stored one's-complement checksum.
 *
 * Returns SI32_TRUE when si32_prot_checksum_f(value) equals @p stored_checksum.
 *
 * @param[in] value            Value to verify.
 * @param[in] stored_checksum  Previously computed XOR-fold checksum.
 * @return SI32_TRUE if integrity holds, SI32_FALSE otherwise.
 * @req{PROT_007}
 */
SI32_ATTR_CONST si32_bool_t si32_prot_checksum_ok_f(si32_t value, si32_t stored_checksum);

/**
 * @brief Encode a protected variable with a data-ID tag.
 *
 * XORs @p value with a data-ID-derived mask to create an encoded word.
 * Provides address-independent encoding for ASIL D variable storage.
 *
 * @param[in]  value    Value to encode.
 * @param[in]  data_id  Unique identifier for this variable.
 * @param[out] result   Pointer to receive the encoded word.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PROT_008}
 */
si32_error_t si32_prot_encode_f(si32_t value, si32_t data_id, si32_t* const result);

/**
 * @brief Decode and verify a data-ID-encoded protected variable.
 *
 * Reverses si32_prot_encode_f.  Simply XORs @p encoded with the data-ID-derived
 * mask to recover the original value.
 *
 * @param[in]  encoded  Encoded word.
 * @param[in]  data_id  Unique identifier used during encoding.
 * @param[out] result   Pointer to receive the decoded value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PROT_009}
 */
si32_error_t si32_prot_decode_f(si32_t encoded, si32_t data_id, si32_t* const result);

/**
 * @brief Check that all three copies of a triple-copy variable are identical.
 *
 * Returns SI32_TRUE only when copy0 == copy1 == copy2 (strict equality,
 * no majority logic).  Useful for periodic monitoring after a known-good write.
 *
 * @param[in] copy0 First copy.
 * @param[in] copy1 Second copy.
 * @param[in] copy2 Third copy.
 * @return SI32_TRUE if all three copies are identical, SI32_FALSE if any copy differs.
 * @req{PROT_010}
 */
SI32_ATTR_CONST si32_bool_t si32_prot_triple_consistent_f(si32_t copy0, si32_t copy1, si32_t copy2);

/** @} */
#endif /* SI32_PROTECTED_H */
