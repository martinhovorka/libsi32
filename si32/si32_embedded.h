// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_embedded.h
 * @brief Embedded utilities: register masking, debounce, watchdog feed, and stack painting.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Microcontroller-oriented utility functions that encapsulate common
 * embedded patterns in portable, integer-only form.  This header
 * provides operations to:
 *
 *  - perform Q16, Q8, and Q31 fixed-point arithmetic (add, sub, mul,
 *    div, abs, floor, ceil, fraction, format conversions);
 *  - compute CRC-8, CRC-16-CCITT, and Fletcher-16 single-byte updates;
 *  - pack and extract 16-bit and 8-bit lanes within 32-bit words;
 *  - perform SIMD-in-a-register operations on packed 16-bit and 8-bit
 *    lanes (saturating add/sub, wrapping add/sub, min, max, average,
 *    absolute value, horizontal sum, SAD);
 *  - apply dead-zone filters, rate limiters, and first-order IIR filters;
 *  - shift debounce history registers and detect stable states;
 *  - encode/decode one-hot and thermometer codes;
 *  - compute PWM compare values and prescaler ratios;
 *  - update simple moving averages;
 *  - saturate values to 16-bit or 8-bit signed range.
 *
 * Functions target MCU inner loops where a single-cycle 32-bit multiply
 * is available but floating-point is absent.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_EMBEDDED_H
#define SI32_EMBEDDED_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup embedded Embedded Computing / Fixed-Point / DSP
 *  @brief Fixed-point arithmetic, CRC, packing, SIMD-in-a-register, and register encoding.
 *
 *  Q16 means 16 fractional bits: 1.0 = 65536.
 *  Q1.31 means 31 fractional bits in signed 32-bit format: 0x7FFFFFFF ~= 1.0.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_primitives.h
 *  @see si32_power.h
 *  @see si32_pwm.h  PWM duty-cycle computation, dead-time insertion, and frequency calculation.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                     | Effect                          | Detection                               | Mitigation                           |
 *  |----------------------------------|---------------------------------|-----------------------------------------|--------------------------------------|
 *  | Register mask targets wrong bits | Peripheral misconfigured        | Mask constant validation at design time | Named mask macros with bit positions |
 *  | Debounce counter overflow        | Stuck in debounce state         | Saturation at max count                 | Counter clamp at threshold           |
 *  | NULL pointer passed              | No register operation performed | NULL check at entry                     | Return SI32_ERROR_NULL_POINTER       |
 *  | Stack paint overwritten silently | High-water-mark under-reported  | Canary word at stack bottom             | Periodic canary verification         |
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
 *  - Types: CHAR_BIT == 8; type widths match stdint.h definitions. Required by all 8x4 byte-lane functions.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Q16 fixed-point division.
 *
 * Computes ((int64_t)a << 16) / b, detecting division by zero and
 * overflow into 32 bits.
 *
 * @param[in]  a      Q16 dividend.
 * @param[in]  b      Q16 divisor (if 0, SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the Q16 quotient (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the Q16 quotient.
 * @post On any error return, *result is unchanged.
 * @req{DSP_001}
 */
si32_error_t si32_dsp_fixed_div_q16_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Convert integer to Q16 fixed-point (a << 16).
 *
 * Returns a << 16. The upper 16 bits of a are silently discarded.
 *
 * @pre a in [-32768, 32767] (not validated by the function; upper 16 bits are silently discarded).
 * @param[in] a Integer value.
 * @return Q16 representation.
 * @req{DSP_019}
 */
SI32_ATTR_CONST si32_t si32_dsp_fixed_from_int_q16_f(const si32_t a);

/**
 * @brief Convert Q16 fixed-point to integer (truncate toward zero).
 *
 * Returns the integer part of a Q16 value by arithmetic right-shift
 * of 16 bits.
 *
 * @param[in] a Q16 value.
 * @return Integer part.
 * @req{DSP_048}
 */
SI32_ATTR_CONST si32_t si32_dsp_fixed_to_int_q16_f(const si32_t a);

/**
 * @brief Convert Q16 fixed-point to integer (round to nearest).
 *
 * Adds 0x8000 (half-unit) before right-shifting by 16 to achieve
 * round-half-up behavior.
 *
 * @param[in] a Q16 value.
 * @return Rounded integer.
 * @req{DSP_049}
 */
SI32_ATTR_CONST si32_t si32_dsp_fixed_round_q16_f(const si32_t a);

/**
 * @brief Generalized fixed-point scaling: (a * b) >> q via 64-bit intermediate.
 *
 * Multiplies a and b in 64 bits, right-shifts by q, then checks that the
 * result fits in 32 bits.
 *
 * @param[in]  a      First operand.
 * @param[in]  b      Second operand.
 * @param[in]  q      Fractional bits to shift right (0..31; if outside this range, SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[out] result Pointer to store the scaled result (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE (q < 0 or q > 31),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the scaled value.
 * @post On any error return, *result is unchanged.
 * @req{DSP_002}
 */
si32_error_t si32_dsp_scale_q_f(const si32_t a, const si32_t b, const si32_t q, si32_t* const result);

/**
 * @brief CRC-8 single-byte update step.
 *
 * Implements a step of CRC computation using polynomial division. The caller
 * manages the running CRC state across data segments.
 *
 * @param[in] crc  Current CRC value (initial: 0x00 or previous CRC, low 8 bits used).
 * @param[in] byte Input byte to process.
 * @return Updated CRC value (value in [0, 255]).
 * @req{DSP_021}
 */
SI32_ATTR_CONST si32_t si32_dsp_crc8_step_f(const si32_t crc, const si32_u8_t byte);

/**
 * @brief CRC-16-CCITT single-byte update step.
 *
 * Implements a step of CRC computation using polynomial division. The caller
 * manages the running CRC state across data segments.
 *
 * @param[in] crc  Current CRC value (initial: 0xFFFF or previous CRC, low 16 bits used).
 * @param[in] byte Input byte to process.
 * @return Updated CRC value (value in [0, 65535]).
 * @req{DSP_050}
 */
SI32_ATTR_CONST si32_t si32_dsp_crc16_step_f(const si32_t crc, const si32_u8_t byte);

/**
 * @brief Fletcher-16 checksum update step.
 *
 * Updates Fletcher-16 state: s1 = (s1 + byte) % 255, s2 = (s2 + s1) % 255,
 * packed as (s2 << 8) | s1.
 *
 * @param[in] state Current Fletcher-16 state (sum1 in low 8 bits, sum2 in next 8 bits).
 * @param[in] byte  Input byte to process.
 * @return Updated Fletcher-16 state (value in [0, 65534]).
 * @req{DSP_051}
 */
SI32_ATTR_CONST si32_t si32_dsp_fletcher16_step_f(const si32_t state, const si32_u8_t byte);

/**
 * @brief Pack two 16-bit values into one 32-bit value (hi in upper half, lo in lower half).
 *
 * Combines via (hi << 16) | (lo & 0xFFFF).
 *
 * @param[in] hi Upper 16-bit value (truncated to 16 bits).
 * @param[in] lo Lower 16-bit value (truncated to 16 bits).
 * @return Packed 32-bit value.
 * @req{DSP_022}
 */
SI32_ATTR_CONST si32_t si32_dsp_pack_16x2_f(const si32_t hi, const si32_t lo);

/**
 * @brief Extract low 16-bit half, sign-extended to 32 bits.
 *
 * Masks the low 16 bits and sign-extends to a full 32-bit value.
 *
 * @param[in] a Packed value.
 * @return Sign-extended low 16 bits.
 * @req{DSP_023}
 */
SI32_ATTR_CONST si32_t si32_dsp_unpack_16_lo_f(const si32_t a);

/**
 * @brief Extract high 16-bit half, sign-extended to 32 bits.
 *
 * Shifts right by 16 and sign-extends to a full 32-bit value.
 *
 * @param[in] a Packed value.
 * @return Sign-extended high 16 bits.
 * @req{DSP_052}
 */
SI32_ATTR_CONST si32_t si32_dsp_unpack_16_hi_f(const si32_t a);

/**
 * @brief Pack four bytes into one 32-bit value (b3 = MSB, b0 = LSB).
 *
 * Combines via (b3 << 24) | (b2 << 16) | (b1 << 8) | b0.
 *
 * @param[in] b3 Most significant byte.
 * @param[in] b2 Second byte.
 * @param[in] b1 Third byte.
 * @param[in] b0 Least significant byte.
 * @return Packed 32-bit value.
 * @req{DSP_053}
 */
SI32_ATTR_CONST si32_t si32_dsp_pack_8x4_f(const si32_u8_t b3, const si32_u8_t b2, const si32_u8_t b1,
                                           const si32_u8_t b0);

/**
 * @brief Extract one of 4 byte lanes from a 32-bit value.
 *
 * Returns (value >> (index * 8)) & 0xFF, or 0 if index is out of
 * range [0, 3].
 *
 * @param[in] value Source value.
 * @param[in] index Byte index (0 = LSB, 3 = MSB).
 * @return Extracted byte (0..255), or 0 if index is out of range.
 * @req{DSP_003}
 */
SI32_ATTR_CONST si32_u8_t si32_dsp_unpack_8_f(const si32_t value, const si32_t index);

/**
 * @brief SIMD-in-a-register: saturating add of two packed 16-bit pairs.
 *
 * Adds corresponding 16-bit lanes independently with signed saturation so
 * that each lane clamps to the representable 16-bit range rather than
 * wrapping.
 *
 * @param[in] a First packed 16x2 value.
 * @param[in] b Second packed 16x2 value.
 * @return Packed result with each 16-bit lane saturated independently.
 * @req{DSP_025}
 */
SI32_ATTR_CONST si32_t si32_dsp_sat_add_16x2_f(const si32_t a, const si32_t b);

/**
 * @brief SIMD-in-a-register: saturating subtract of two packed 16-bit pairs.
 *
 * Subtracts corresponding 16-bit lanes independently with signed saturation
 * so that each lane clamps to the representable 16-bit range rather than
 * wrapping.
 *
 * @param[in] a First packed 16x2 value.
 * @param[in] b Second packed 16x2 value.
 * @return Packed result with each 16-bit lane saturated independently.
 * @req{DSP_054}
 */
SI32_ATTR_CONST si32_t si32_dsp_sat_sub_16x2_f(const si32_t a, const si32_t b);

/**
 * @brief Convert CLZ to normalization shift amount (31 - clz for positive values).
 *
 * Returns 31 minus the MSB position for left-justification, or 0 if
 * the input is non-positive.
 *
 * @param[in] a Positive value to normalize.
 * @return Shift amount needed to left-justify the MSB (value in [0, 31]), or 0 if a <= 0.
 * @req{DSP_055}
 */
SI32_ATTR_CONST si32_t si32_dsp_clz_to_shift_f(const si32_t a);

/**
 * @brief Convert Q16 to Q1.31 format.
 *
 * Left-shifts by 15 bits. Returns SI32_ERROR_OVERFLOW if the result
 * does not fit in 32 bits.
 *
 * @param[in]  a      Q16 value.
 * @param[out] result Pointer to store the Q1.31 value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the Q1.31 value.
 * @post On any error return, *result is unchanged.
 * @req{DSP_004}
 */
si32_error_t si32_dsp_from_q16_to_q31_f(const si32_t a, si32_t* const result);

/**
 * @brief Convert Q1.31 to Q16 format.
 *
 * Right-shifts by 15 bits, discarding the lowest 15 fractional bits.
 *
 * @param[in]  a      Q1.31 value.
 * @param[out] result Pointer to store the Q16 value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the Q16 value.
 * @post On any error return, *result is unchanged.
 * @req{DSP_005}
 */
si32_error_t si32_dsp_from_q31_to_q16_f(const si32_t a, si32_t* const result);

/**
 * @brief Q16 fixed-point addition with overflow check.
 *
 * Widens both Q16 operands to 64 bits, adds, and returns
 * SI32_ERROR_OVERFLOW if the sum exceeds the 32-bit range.
 *
 * @param[in]  a      Q16 addend.
 * @param[in]  b      Q16 addend.
 * @param[out] result Pointer to store the Q16 sum (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the Q16 sum.
 * @post On any error return, *result is unchanged.
 * @req{DSP_006}
 */
si32_error_t si32_dsp_fixed_add_q16_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Q16 fixed-point subtraction with overflow check.
 *
 * Widens both Q16 operands to 64 bits, subtracts, and returns
 * SI32_ERROR_OVERFLOW if the difference exceeds the 32-bit range.
 *
 * @param[in]  a      Q16 minuend.
 * @param[in]  b      Q16 subtrahend.
 * @param[out] result Pointer to store the Q16 difference (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the Q16 difference.
 * @post On any error return, *result is unchanged.
 * @req{DSP_007}
 */
si32_error_t si32_dsp_fixed_sub_q16_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Q16 fixed-point absolute value with overflow check.
 *
 * Returns |a|. The only unrepresentable case is a == INT32_MIN,
 * for which SI32_ERROR_OVERFLOW is returned.
 *
 * @param[in]  a      Q16 value.
 * @param[out] result Pointer to store |a| in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains |a| in Q16.
 * @post On any error return, *result is unchanged.
 * @req{DSP_008}
 */
si32_error_t si32_dsp_fixed_abs_q16_f(const si32_t a, si32_t* const result);

/**
 * @brief Floor of Q16 value: clear fractional bits, round toward negative infinity.
 *
 * Masks off the low 16 bits: a & 0xFFFF0000.
 *
 * @param[in] a Q16 value.
 * @return Floored Q16 value (fractional part is zero).
 * @req{DSP_056}
 */
SI32_ATTR_CONST si32_t si32_dsp_fixed_floor_q16_f(const si32_t a);

/**
 * @brief Ceiling of Q16 value: round up toward positive infinity.
 *
 * Returns floor(a) + 65536 if the fractional part is non-zero,
 * otherwise returns a unchanged.
 *
 * @param[in] a Q16 value.
 * @return Ceiling Q16 value.
 * @req{DSP_057}
 */
SI32_ATTR_CONST si32_t si32_dsp_fixed_ceil_q16_f(const si32_t a);

/**
 * @brief Fractional part of Q16 value (low 16 bits as Q0.16).
 *
 * Masks off the integer portion: value & 0xFFFF.
 *
 * @param[in] a Q16 value.
 * @return Fractional portion (always non-negative).
 * @req{DSP_031}
 */
SI32_ATTR_CONST si32_t si32_dsp_fixed_frac_q16_f(const si32_t a);

/**
 * @brief Convert a fraction num/den to Q16 fixed-point.
 *
 * Computes (num << 16) / den via 64-bit intermediate.
 *
 * @param[in]  num    Numerator.
 * @param[in]  den    Denominator (if 0, SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the Q16 value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the Q16 representation of num/den.
 * @post On any error return, *result is unchanged.
 * @req{DSP_009}
 */
si32_error_t si32_dsp_fixed_from_frac_q16_f(const si32_t num, const si32_t den, si32_t* const result);

/**
 * @brief Q23.8 fixed-point multiply via 64-bit intermediate.
 *
 * Computes ((int64_t)a * b) >> 8 with 32-bit overflow check.
 *
 * @param[in]  a      Q23.8 multiplicand.
 * @param[in]  b      Q23.8 multiplier.
 * @param[out] result Pointer to store the Q23.8 product (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the Q23.8 product.
 * @post On any error return, *result is unchanged.
 * @req{DSP_010}
 */
si32_error_t si32_dsp_fixed_mul_q8_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Q23.8 fixed-point divide.
 *
 * Computes ((int64_t)a << 8) / b with division-by-zero and overflow
 * detection.
 *
 * @param[in]  a      Q23.8 dividend.
 * @param[in]  b      Q23.8 divisor (if 0, SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the Q23.8 quotient (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the Q23.8 quotient.
 * @post On any error return, *result is unchanged.
 * @req{DSP_011}
 */
si32_error_t si32_dsp_fixed_div_q8_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Convert integer to Q23.8 fixed-point (a << 8).
 *
 * Returns a << 8. The upper 8 bits of a are silently discarded.
 *
 * @pre a in [-128, 127] (not validated by the function; upper 8 bits are silently discarded).
 * @param[in] a Integer value.
 * @return Q23.8 representation.
 * @req{DSP_058}
 */
SI32_ATTR_CONST si32_t si32_dsp_fixed_from_int_q8_f(const si32_t a);

/**
 * @brief Convert Q23.8 fixed-point to integer (truncate toward zero).
 *
 * Performs arithmetic right-shift by 8 bits.
 *
 * @param[in] a Q23.8 value.
 * @return Truncated integer.
 * @req{DSP_059}
 */
SI32_ATTR_CONST si32_t si32_dsp_fixed_to_int_q8_f(const si32_t a);

/**
 * @brief Parallel wrapping add of 2 packed 16-bit values.
 *
 * Treats the 32-bit word as two independent 16-bit lanes and adds
 * corresponding lanes with unsigned wrapping. Each lane wraps independently
 * without affecting the adjacent lane.
 *
 * @param[in] a Packed [hi16:lo16].
 * @param[in] b Packed [hi16:lo16].
 * @return Packed sum with independent 16-bit wrapping.
 * @req{DSP_035}
 */
SI32_ATTR_CONST si32_t si32_dsp_add_16x2_f(const si32_t a, const si32_t b);

/**
 * @brief Parallel wrapping sub of 2 packed 16-bit values.
 *
 * Treats the 32-bit word as two independent 16-bit lanes and subtracts
 * corresponding lanes with unsigned wrapping. Each lane wraps independently
 * without affecting the adjacent lane.
 *
 * @param[in] a Packed [hi16:lo16].
 * @param[in] b Packed [hi16:lo16].
 * @return Packed difference with independent 16-bit wrapping.
 * @req{DSP_036}
 */
SI32_ATTR_CONST si32_t si32_dsp_sub_16x2_f(const si32_t a, const si32_t b);

/**
 * @brief Parallel wrapping add of 4 packed unsigned bytes.
 *
 * Treats the 32-bit word as four independent 8-bit lanes and adds
 * corresponding lanes with unsigned wrapping. Each byte lane wraps
 * independently without carry into the adjacent lane.
 *
 * @param[in] a Packed [b3:b2:b1:b0].
 * @param[in] b Packed [b3:b2:b1:b0].
 * @return Packed byte-wise sum with wrapping.
 * @req{DSP_060}
 */
SI32_ATTR_CONST si32_t si32_dsp_add_8x4_f(const si32_t a, const si32_t b);

/**
 * @brief Parallel wrapping sub of 4 packed unsigned bytes.
 *
 * Treats the 32-bit word as four independent 8-bit lanes and subtracts
 * corresponding lanes with unsigned wrapping. Each byte lane wraps
 * independently without borrow from the adjacent lane.
 *
 * @param[in] a Packed [b3:b2:b1:b0].
 * @param[in] b Packed [b3:b2:b1:b0].
 * @return Packed byte-wise difference with wrapping.
 * @req{DSP_061}
 */
SI32_ATTR_CONST si32_t si32_dsp_sub_8x4_f(const si32_t a, const si32_t b);

/**
 * @brief Saturating parallel add of 4 packed unsigned bytes.
 *
 * Adds corresponding byte lanes independently with unsigned saturation so
 * that each byte clamps to 0xFF rather than wrapping around.
 *
 * @param[in] a Packed [b3:b2:b1:b0].
 * @param[in] b Packed [b3:b2:b1:b0].
 * @return Packed byte-wise saturating sum (clamped to 0xFF per byte).
 * @req{DSP_037}
 */
SI32_ATTR_CONST si32_t si32_dsp_sat_add_8x4_f(const si32_t a, const si32_t b);

/**
 * @brief Saturating parallel sub of 4 packed unsigned bytes.
 *
 * Subtracts corresponding byte lanes independently with unsigned saturation
 * so that each byte clamps to 0x00 on underflow rather than wrapping
 * around.
 *
 * @param[in] a Packed [b3:b2:b1:b0].
 * @param[in] b Packed [b3:b2:b1:b0].
 * @return Packed byte-wise saturating difference (clamped to 0x00 per byte).
 * @req{DSP_038}
 */
SI32_ATTR_CONST si32_t si32_dsp_sat_sub_8x4_f(const si32_t a, const si32_t b);

/**
 * @brief Byte-wise average with rounding: ((a+b+1)>>1) per byte.
 *
 * Extracts each byte lane from both packed values, computes
 * ((a_i + b_i + 1) >> 1) per lane, and re-packs.
 *
 * @param[in] a Packed [b3:b2:b1:b0].
 * @param[in] b Packed [b3:b2:b1:b0].
 * @return Packed byte-wise rounded average.
 * @req{DSP_062}
 */
SI32_ATTR_CONST si32_t si32_dsp_avg_8x4_f(const si32_t a, const si32_t b);

/**
 * @brief Byte-wise unsigned maximum of 4 packed bytes.
 *
 * Treats the 32-bit word as four packed unsigned bytes and returns the largest
 * among them. This is useful for SIMD-style parallel maximum operations on
 * packed byte data.
 *
 * @param[in] a Packed [b3:b2:b1:b0].
 * @param[in] b Packed [b3:b2:b1:b0].
 * @return Packed byte-wise maximum.
 * @req{DSP_063}
 */
SI32_ATTR_CONST si32_t si32_dsp_max_8x4_f(const si32_t a, const si32_t b);

/**
 * @brief Byte-wise unsigned minimum of 4 packed bytes.
 *
 * Treats the 32-bit word as four packed unsigned bytes and returns the
 * smallest among them. This is useful for SIMD-style parallel minimum
 * operations on packed byte data.
 *
 * @param[in] a Packed [b3:b2:b1:b0].
 * @param[in] b Packed [b3:b2:b1:b0].
 * @return Packed byte-wise minimum.
 * @req{DSP_039}
 */
SI32_ATTR_CONST si32_t si32_dsp_min_8x4_f(const si32_t a, const si32_t b);

/**
 * @brief Dead-zone filter: output is 0 when |value| < threshold, else value -/+ threshold.
 *
 * Returns 0 if |value| < threshold; otherwise subtracts threshold
 * toward zero (positive values get -threshold, negative get +threshold).
 *
 * @param[in] value     Input signal value.
 * @param[in] threshold Dead-zone half-width (must be >= 0).
 * @return Filtered value (0 if |value| < threshold, else value adjusted toward zero by threshold).
 * @req{DSP_040}
 */
SI32_ATTR_CONST si32_t si32_dsp_dead_zone_f(const si32_t value, const si32_t threshold);

/**
 * @brief Rate limiter: move current toward target by at most max_delta per step.
 *
 * Computes the difference (target - current) and clamps the change to
 * [-max_delta, max_delta].
 *
 * @param[in] current   Current value.
 * @param[in] target    Target value.
 * @param[in] max_delta Maximum change per step (must be > 0).
 * @return New value (current +/- min(|target - current|, max_delta)).
 * @req{DSP_064}
 */
SI32_ATTR_CONST si32_t si32_dsp_rate_limit_f(const si32_t current, const si32_t target, const si32_t max_delta);

/**
 * @brief First-order IIR filter step in Q16: out = prev*(1-alpha) + input*alpha.
 *
 * Computes prev_out + ((input - prev_out) * alpha) >> 16 via 64-bit
 * intermediate with overflow check.
 * @pre alpha in [0, 65536] (not validated by the function).
 *
 * @param[in]  prev_out Previous filter output (Q16).
 * @param[in]  input    Current input sample (Q16).
 * @param[in]  alpha    Filter coefficient (Q16, in [0, 65536]).
 * @param[out] result   Pointer to store the filtered output (Q16; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the filtered Q16 output.
 * @post On any error return, *result is unchanged.
 * @req{DSP_012}
 */
si32_error_t si32_dsp_iir_step_q16_f(const si32_t prev_out, const si32_t input, const si32_t alpha,
                                     si32_t* const result);

/**
 * @brief Shift new bit into history register for debouncing (shift left, OR in new_bit).
 *
 * Computes (history << 1) | (new_bit ? 1 : 0) to maintain a
 * sliding window of recent samples.
 *
 * @param[in] history Current debounce history register.
 * @param[in] new_bit New sample (0 or 1).
 * @return Updated history register.
 * @req{DSP_042}
 */
SI32_ATTR_CONST si32_t si32_dsp_debounce_shift_f(const si32_t history, const si32_t new_bit);

/**
 * @brief Priority encoder: returns position of the highest set bit, -1 if zero.
 *
 * Scans from MSB to LSB to find the highest set bit position;
 * returns -1 when no bits are set.
 *
 * @param[in] mask Input bitmask.
 * @return Bit position (31..0) of the highest set bit, or -1 if mask == 0.
 * @req{DSP_065}
 */
SI32_ATTR_CONST si32_t si32_dsp_priority_encode_f(const si32_t mask);

/**
 * @brief Convert thermometer code to binary count (e.g. 0b00001111 -> 4).
 *
 * Counts the number of contiguous low bits set via shift-and-count loop.
 *
 * @param[in] therm Thermometer code (contiguous low bits set).
 * @return Number of contiguous low bits set (value in [0, 32]).
 * @note Complexity: O(n) where n is the number of contiguous low bits set; maximum 32 iterations.
 * @req{DSP_066}
 */
SI32_ATTR_CONST si32_t si32_dsp_thermometer_to_binary_f(const si32_t therm);

/**
 * @brief Convert binary count to thermometer code: (1 << n) - 1.
 *
 * Returns a mask with the lowest n bits set; clamps n to [0, 32].
 *
 * @param[in] n Number of bits to set (0..32).
 * @return Thermometer code with the lowest n bits set (value in [0, 0x7FFFFFFF] for n in [0, 31]; 0xFFFFFFFF if n >= 32).
 * @req{DSP_043}
 */
SI32_ATTR_CONST si32_t si32_dsp_binary_to_thermometer_f(const si32_t n);

/**
 * @brief Convert one-hot encoding to bit position. Returns -1 if not one-hot.
 *
 * Returns the position of the single set bit, or -1 if the value
 * is zero or has more than one bit set.
 *
 * @param[in] onehot One-hot encoded value.
 * @return Bit position (0..31) or -1 if input is not one-hot.
 * @req{DSP_044}
 */
SI32_ATTR_CONST si32_t si32_dsp_onehot_to_binary_f(const si32_t onehot);

/**
 * @brief Convert bit position to one-hot encoding: 1 << pos.
 *
 * Returns 1 << pos.
 *
 * @param[in]  pos    Bit position (0..31; if outside this range, SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[out] result Pointer to store the one-hot value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, *result contains (1 << pos).
 * @post On any error return, *result is unchanged.
 * @req{DSP_013}
 */
si32_error_t si32_dsp_binary_to_onehot_f(const si32_t pos, si32_t* const result);

/**
 * @brief Check if exactly one bit is set (one-hot validation).
 *
 * Returns SI32_TRUE when a != 0 && (a & (a - 1)) == 0.
 *
 * @param[in] a Value to test.
 * @return SI32_TRUE if exactly one bit is set, SI32_FALSE otherwise.
 * @req{DSP_014}
 */
SI32_ATTR_CONST si32_bool_t si32_dsp_is_onehot_f(const si32_t a);

/**
 * @brief SIMD-in-register: packed 16-bit multiply (low 16 bits of each product).
 *
 * Unpacks both operands into two 16-bit lanes, multiplies each pair,
 * and re-packs the low 16 bits of each product.
 *
 * @param[in] a First packed 16-bit pair.
 * @param[in] b Second packed 16-bit pair.
 * @return Packed result with low 16 bits of each product.
 * @req{DSP_067}
 */
SI32_ATTR_CONST si32_t si32_dsp_mul_16x2_f(const si32_t a, const si32_t b);

/**
 * @brief SIMD-in-register: packed 16-bit absolute value (saturating).
 *
 * Computes the absolute value of each packed 16-bit lane independently with
 * saturation so that -32768 maps to 32767 rather than overflowing.
 *
 * @param[in] a Packed 16-bit pair.
 * @return Packed result with absolute values.
 * @req{DSP_068}
 */
SI32_ATTR_CONST si32_t si32_dsp_abs_16x2_f(const si32_t a);

/**
 * @brief SIMD-in-register: packed 8-bit absolute value.
 *
 * Extracts each byte lane, negates if negative, and re-packs all
 * four absolute values.
 *
 * @param[in] a Packed 4-byte value.
 * @return Packed result with absolute values per byte.
 * @req{DSP_045}
 */
SI32_ATTR_CONST si32_t si32_dsp_abs_8x4_f(const si32_t a);

/**
 * @brief Horizontal add: sum of two packed 16-bit halves.
 *
 * Unpacks both 16-bit lanes and returns their sum.
 *
 * @param[in] a Packed 16-bit pair.
 * @return Sum of the two sign-extended 16-bit halves (value in [-65536, 65534]).
 * @req{DSP_046}
 */
SI32_ATTR_CONST si32_t si32_dsp_hadd_16x2_f(const si32_t a);

/**
 * @brief Horizontal add: sum of four packed bytes.
 *
 * Extracts all four byte lanes and returns their accumulated sum.
 *
 * @param[in] a Packed 4-byte value.
 * @return Sum of all four unsigned byte lanes (value in [0, 1020]).
 * @req{DSP_069}
 */
SI32_ATTR_CONST si32_t si32_dsp_hadd_8x4_f(const si32_t a);

/**
 * @brief Sum of absolute differences of 4 packed byte pairs.
 *
 * Extracts corresponding byte lanes from both operands and accumulates
 * |a_i - b_i| for all four pairs.
 *
 * @param[in] a First packed 4-byte value.
 * @param[in] b Second packed 4-byte value.
 * @return Sum of |a_i - b_i| for each byte lane (value in [0, 1020]).
 * @req{DSP_070}
 */
SI32_ATTR_CONST si32_t si32_dsp_sad_8x4_f(const si32_t a, const si32_t b);

/**
 * @brief PWM compare value: period * duty_percent / 100.
 *
 * Returns (period * duty_percent) / 100 via 64-bit intermediate.
 *
 * @param[in]  period       PWM period in ticks (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[in]  duty_percent Duty cycle percentage (0..100; if outside this range, SI32_ERROR_OUT_OF_RANGE is returned).
 * @param[out] result       Pointer to store the compare value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_DOMAIN.
 * @post On success, *result contains the PWM compare value.
 * @post On any error return, *result is unchanged.
 * @req{DSP_015}
 */
si32_error_t si32_dsp_pwm_duty_f(const si32_t period, const si32_t duty_percent, si32_t* const result);

/**
 * @brief Nearest prescaler value: round(clk_hz / target_hz).
 *
 * Computes (clk_hz + target_hz / 2) / target_hz.
 *
 * @param[in]  clk_hz    Input clock frequency in Hz (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[in]  target_hz Desired output frequency in Hz (if <= 0, SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result    Pointer to store the prescaler value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         SI32_ERROR_DOMAIN.
 * @post On success, *result contains the prescaler value.
 * @post On any error return, *result is unchanged.
 * @req{DSP_016}
 */
si32_error_t si32_dsp_timer_prescaler_f(const si32_t clk_hz, const si32_t target_hz, si32_t* const result);

/**
 * @brief Simple moving average update: avg + (sample - avg) / n.
 *
 * Performs one incremental SMA update step. Computes the new average by
 * adding the correction (sample - avg) / n to the current average.
 *
 * @param[in]  avg    Current average.
 * @param[in]  sample New sample.
 * @param[in]  n      Window size (if <= 0, SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store the updated average (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result contains the updated moving average.
 * @post On any error return, *result is unchanged.
 * @req{DSP_017}
 */
si32_error_t si32_dsp_moving_avg_step_f(const si32_t avg, const si32_t sample, const si32_t n, si32_t* const result);

/**
 * @brief Saturate to signed 16-bit range [-32768, 32767].
 *
 * Clamps the value to [-32768, 32767] via two sequential comparisons.
 *
 * @param[in] a Input value.
 * @return Value clamped to signed 16-bit range (value in [-32768, 32767]).
 * @req{DSP_071}
 */
SI32_ATTR_CONST si32_t si32_dsp_signed_saturate_16_f(const si32_t a);

/**
 * @brief Saturate to signed 8-bit range [-128, 127].
 *
 * Clamps the value to [-128, 127] via two sequential comparisons.
 *
 * @param[in] a Input value.
 * @return Value clamped to signed 8-bit range (value in [-128, 127]).
 * @req{DSP_072}
 */
SI32_ATTR_CONST si32_t si32_dsp_signed_saturate_8_f(const si32_t a);

/** @} */

#endif /* SI32_EMBEDDED_H */
