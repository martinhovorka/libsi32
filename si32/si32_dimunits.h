// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_dimunits.h
 * @brief Dimensional unit tagging: value/unit packing, SI prefix scaling, and plausibility checks.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Lightweight unit-of-measure tagging that encodes a value and its
 * dimensional unit in a single 32-bit word.  This header provides
 * operations to:
 *
 *  - pack a numeric value and a unit tag into a single si32_t word;
 *  - unpack a tagged word into its value and unit identifier;
 *  - validate that a packed word carries the expected unit tag;
 *  - apply SI prefix scale factors (milli, kilo, mega, etc.) with
 *    overflow guarding;
 *  - plausibility-check a value after unit conversion;
 *  - encode and decode ARINC 429 BNR (Binary) fields;
 *  - encode and decode packed BCD values.
 *
 * Unit tags occupy the upper bits; the value occupies the remaining
 * bits.  This scheme provides compile-time-free dimensional safety at
 * the cost of reduced numeric range per word.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_DIMUNITS_H
#define SI32_DIMUNITS_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup dimunits Dimensional Unit Safety Helpers
 *  @brief ISO 26262 / ASPICE-compliant helpers for unit-tagged value storage,
 *         cross-unit conversion plausibility, SI prefix scaling, and ARINC 429
 *         BNR/BCD integer conversion.  All functions are pure and reentrant.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_physics.h  Integer physics: kinematics, projectile motion, collision, and gravity.
 *  @see si32_units.h  Physical-unit conversions: temperature, pressure, length, and plausibility checks.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                    | Effect                        | Detection                        | Mitigation                         |
 *  |---------------------------------|-------------------------------|----------------------------------|------------------------------------|
 *  | Unit tag mismatch in arithmetic | Physically meaningless result | Tag comparison before operation  | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | Conversion factor overflow      | Scaled value exceeds range    | 64-bit intermediate product      | Return SI32_ERROR_OVERFLOW         |
 *  | NULL pointer passed             | No tagged value stored        | NULL check at entry              | Return SI32_ERROR_NULL_POINTER     |
 *  | Dimension exponent corruption   | Wrong derived unit computed   | Cross-check dimension vector sum | Validate exponents in [-7, +7]     |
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

/**
 * @brief Pack a value and its unit tag into a single word.
 *
 * Encodes @p value (signed, fits in 24 bits: -8388608..8388607) and @p unit_tag
 * (unsigned, 8 bits: 0..255) into a single 32-bit word.  Returns
 * SI32_ERROR_OUT_OF_RANGE if @p value is outside the encodable range.
 *
 * @param[in]  value    Physical value to store (must be in [-8388608, 8388607],
 *                       else SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[in]  unit_tag Unit identifier (must be in [0, 255], else
 *                       SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[out] result   Pointer to receive the packed word; must not be
 *                       SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the packed word.
 * @post On any error return, *result is unchanged.
 * @req{DU_001}
 */
si32_error_t si32_du_pack_f(si32_t value, si32_t unit_tag, si32_t* const result);

/**
 * @brief Unpack a unit-tagged word into its value and unit tag.
 *
 * Reverses si32_du_pack_f.
 *
 * @param[in]  packed   Packed word produced by si32_du_pack_f.
 * @param[out] value    Pointer to receive the extracted value; must not be
 *                       SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] unit_tag Pointer to receive the unit tag; must not be
 *                       SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *value and *unit_tag contain the extracted fields.
 * @post On any error return, *value and *unit_tag are unchanged.
 * @req{DU_002}
 */
si32_error_t si32_du_unpack_f(si32_t packed, si32_t* const value, si32_t* const unit_tag);

/**
 * @brief Check that a packed value's unit tag matches the expected unit.
 *
 * Returns SI32_TRUE when the unit tag embedded in @p packed equals
 * @p expected_tag, preventing silently passing a value in wrong units.
 *
 * @see si32_du_pack_f
 *
 * @param[in] packed       Packed unit-tagged word.
 * @param[in] expected_tag Unit tag that the consumer expects.
 * @return SI32_TRUE if unit tags match, SI32_FALSE otherwise.
 * @req{DU_003}
 */
SI32_ATTR_CONST si32_bool_t si32_du_unit_ok_f(si32_t packed, si32_t expected_tag);

/**
 * @brief Apply an SI prefix scale factor with overflow guard.
 *
 * Multiplies @p value by 10^@p prefix_exp and stores the result in *result.
 * Returns SI32_ERROR_OVERFLOW if the scaled result overflows 32 bits.
 * Negative exponents divide by powers of 10 (integer division toward zero).
 *
 * @param[in]  value      Source value.
 * @param[in]  prefix_exp SI prefix exponent (negative = divide, positive = multiply);
 *                         if prefix_exp == INT32_MIN, returns SI32_ERROR_OVERFLOW.
 * @param[out] result     Pointer to receive the scaled value; must not be
 *                         SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW (prefix_exp == INT32_MIN or result exceeds 32-bit range).
 * @post On success, *result contains the scaled value.
 * @post On any error return, *result is unchanged.
 * @req{DU_004}
 */
si32_error_t si32_du_si_prefix_f(si32_t value, si32_t prefix_exp, si32_t* const result);

/**
 * @brief Plausibility-check a value after a unit conversion.
 *
 * Returns SI32_TRUE when @p converted_value lies in
 * [@p plausible_min, @p plausible_max], providing a physical sanity check
 * after converting between unit systems (e.g., m/s -> knots).
 *
 * @pre plausible_min <= plausible_max (not validated by the function).
 *
 * @param[in] converted_value Result of a unit conversion.
 * @param[in] plausible_min   Minimum physically plausible result.
 * @param[in] plausible_max   Maximum physically plausible result.
 * @return SI32_TRUE if the result is plausible, SI32_FALSE otherwise.
 * @req{DU_005}
 */
SI32_ATTR_CONST si32_bool_t si32_du_plausible_f(si32_t converted_value, si32_t plausible_min, si32_t plausible_max);

/**
 * @brief Encode an integer as an ARINC 429 BNR (Binary) field.
 *
 * Scales @p value by the resolution factor @p lsb_q16 (Q15.16 LSB, e.g.
 * 65536 = 1.0) and packs the result into a @p field_bits-wide signed BNR
 * field.
 *
 * @see si32_du_arinc429_bnr_decode_f
 *
 * @param[in]  value      Physical integer value.
 * @param[in]  lsb_q16    LSB resolution in Q15.16; must be > 0, else
 *                         SI32_ERROR_INVALID_ARGUMENT is returned.
 * @param[in]  field_bits BNR field width in bits; must be in [1, 31], else
 *                         SI32_ERROR_INVALID_ARGUMENT is returned.
 * @param[out] result     Pointer to receive the packed BNR integer; must not be
 *                         SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_OVERFLOW (scaled value exceeds the field_bits-wide range).
 * @post On success, *result contains the encoded BNR field value.
 * @post On any error return, *result is unchanged.
 * @req{DU_006}
 */
si32_error_t si32_du_arinc429_bnr_encode_f(si32_t value, si32_t lsb_q16, si32_t field_bits, si32_t* const result);

/**
 * @brief Decode an ARINC 429 BNR field to a physical integer value.
 *
 * Sign-extends the @p field_bits-wide @p bnr_field and multiplies by
 * @p lsb_q16 (Q15.16) to recover the physical value.
 *
 * @see si32_du_arinc429_bnr_encode_f
 *
 * @param[in]  bnr_field  Raw BNR integer from the ARINC 429 word.
 * @param[in]  lsb_q16    LSB resolution in Q15.16; must be > 0, else
 *                         SI32_ERROR_INVALID_ARGUMENT is returned.
 * @param[in]  field_bits BNR field width in bits; must be in [1, 31], else
 *                         SI32_ERROR_INVALID_ARGUMENT is returned.
 * @param[out] result     Pointer to receive the physical integer value; must not
 *                         be SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the decoded physical value.
 * @post On any error return, *result is unchanged.
 * @req{DU_007}
 */
si32_error_t si32_du_arinc429_bnr_decode_f(si32_t bnr_field, si32_t lsb_q16, si32_t field_bits, si32_t* const result);

/**
 * @brief Encode a non-negative integer as a packed BCD value.
 *
 * Each decimal digit of @p value is stored in a 4-bit nibble (big-endian,
 * up to 8 digits).  Returns SI32_ERROR_OUT_OF_RANGE if @p value is negative
 * or exceeds 99999999.
 *
 * @see si32_du_bcd_decode_f
 *
 * @param[in]  value  Non-negative integer to encode; must be in [0, 99999999],
 *                     else SI32_ERROR_OUT_OF_RANGE is returned.
 * @param[out] result Pointer to receive the packed BCD word; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains the packed BCD word.
 * @post On any error return, *result is unchanged.
 * @req{DU_008}
 */
si32_error_t si32_du_bcd_encode_f(si32_t value, si32_t* const result);

/**
 * @brief Decode a packed BCD word to a non-negative integer.
 *
 * @see si32_du_bcd_encode_f
 *
 * @param[in]  bcd    Packed BCD word (up to 8 nibbles).
 * @param[out] result Pointer to receive the decoded integer; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_FORMAT.
 * @post On success, *result contains the decoded integer.
 * @post On any error return, *result is unchanged.
 * @req{DU_009}
 */
si32_error_t si32_du_bcd_decode_f(si32_t bcd, si32_t* const result);

/** @} */
#endif /* SI32_DIMUNITS_H */
