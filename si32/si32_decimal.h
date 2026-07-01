// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_decimal.h
 * @brief Base-10 scaled integer decimal arithmetic.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Base-10 scaled-integer decimal arithmetic for financial, metrological,
 * and human-readable numeric computations.  This header provides
 * operations to:
 *
 *  - construct decimals from an unscaled mantissa and a scale factor;
 *  - normalize (remove trailing zeros) and rescale to a target scale;
 *  - add, subtract, multiply, and divide decimal values;
 *  - round using banker's, floor, ceiling, half-up, and half-away modes;
 *  - parse decimal values from digit strings and format to buffers;
 *  - shift the decimal point (multiply/divide by powers of ten);
 *  - compute tax amounts, simple interest, and basis-point rates;
 *  - compare, negate, and compute absolute values.
 *
 * Internally, values are represented as (unscaled: si32_t, scale: si32_t)
 * pairs where value = unscaled * 10^(-scale).  Widening to si32_i64_t
 * prevents intermediate overflow in multiply and divide.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_DECIMAL_H
#define SI32_DECIMAL_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup decimal Decimal and Fixed-Decimal Arithmetic
 *  @brief Base-10 scaled integer helpers for engineering and financial style work.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_convert.h
 *  @see si32_fixed.h
 *
 *  @par Numerical Properties
 *  - Representation: value = mantissa * 10^(-scale), scale in [0, 9].
 *  - Rounding: Truncation toward zero on scale reduction.
 *  - Precision: Exact within representable range; overflow-checked.
 *  - Range: Limited by si32_t mantissa [-2147483648, 2147483647].
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                | Effect                                | Detection                            | Mitigation                         |
 *  |-----------------------------|---------------------------------------|--------------------------------------|------------------------------------|
 *  | Scale factor mismatch       | Result off by powers of 10            | Explicit scale parameter validation  | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | Overflow in scaled multiply | Product exceeds 32-bit range          | 64-bit intermediate with range check | Return SI32_ERROR_OVERFLOW         |
 *  | NULL pointer passed         | No result written                     | NULL check at entry                  | Return SI32_ERROR_NULL_POINTER     |
 *  | Rounding bias accumulation  | Systematic drift over many operations | Round-half-to-even option            | Banker's rounding variant          |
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
 *  - Type widths: CHAR_BIT == 8; type widths match stdint.h definitions.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *  - Concurrency: All functions are reentrant and free of shared mutable state.
 *  - Stack: Bounded O(1) stack usage; no recursion.
 *  - Memory: No dynamic allocation; no global mutable state.
 *
 *  @{
 */
/* clang-format on */

/** @brief Decimal number represented as unscaled integer * 10^(-scale). */
typedef struct
{
    si32_t unscaled; /**< Integer mantissa. */
    si32_t scale;    /**< Number of decimal places (non-negative). */
} si32_decimal_t;

/**
 * @brief Construct a decimal value from unscaled mantissa and scale.
 *
 * Stores the given mantissa and scale directly without normalisation.
 *
 * @param[in]  unscaled Integer mantissa.
 * @param[in]  scale    Number of decimal places; must be >= 0, else SI32_ERROR_DOMAIN
 *                      is returned.  Must not alias @p result.
 * @param[out] result   Pointer to store the constructed decimal; must not be
 *                      SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (scale < 0).
 * @post On success, *result contains the constructed decimal.
 * @post On any error return, *result is unchanged.
 * @req{DEC_001}
 */
si32_error_t si32_dec_make_f(const si32_t unscaled, const si32_t scale, si32_decimal_t* const result);

/**
 * @brief Remove trailing zeros from the unscaled value, reducing scale.
 *
 * Divides the mantissa by 10 repeatedly while the last digit is zero,
 * decrementing scale by one for each trailing zero removed.
 *
 * @param[in]  value  Input decimal.
 * @param[out] result Pointer to store the normalized decimal; must not be
 *                    SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @pre value.scale >= 0 (not validated by the function).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the normalized decimal.
 * @post On any error return, *result is unchanged.
 * @req{DEC_002}
 */
si32_error_t si32_dec_normalize_f(const si32_decimal_t value, si32_decimal_t* const result);

/**
 * @brief Rescale a decimal to a target scale (can truncate).
 *
 * When increasing scale, multiplies the mantissa by 10^diff using 64-bit
 * widening. When decreasing scale, truncates via integer division by
 * 10^diff (fractional digits are discarded, not rounded).
 *
 * @param[in]  value        Input decimal.
 * @param[in]  target_scale Desired scale; must be >= 0, else SI32_ERROR_DOMAIN
 *                          is returned.
 * @param[out] result       Pointer to store the rescaled decimal; must not be
 *                          SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @warning Truncates when decreasing scale; use a rounding function for
 *          controlled rounding.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the rescaled decimal.
 * @post On any error return, *result is unchanged.
 * @req{DEC_003}
 */
si32_error_t si32_dec_rescale_f(const si32_decimal_t value, const si32_t target_scale, si32_decimal_t* const result);

/**
 * @brief Add two decimal values.
 *
 * Aligns both operands to a common scale by multiplying the coarser
 * operand by the appropriate power of 10, then adds the unscaled values
 * with 64-bit overflow detection.
 *
 * @param[in]  left   First operand.
 * @param[in]  right  Second operand.
 * @param[out] result Pointer to store the sum; must not be SI32_NULL_PTR,
 *                    else SI32_ERROR_NULL_POINTER is returned.
 * @pre Both operand scales >= 0 (not validated by the function).
 * @warning Scale alignment can overflow if the scale difference exceeds
 *          9 digits.
 * @note The result scale equals max(left.scale, right.scale).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the sum.
 * @post On any error return, *result is unchanged.
 * @req{DEC_004}
 */
si32_error_t si32_dec_add_f(const si32_decimal_t left, const si32_decimal_t right, si32_decimal_t* const result);

/**
 * @brief Subtract two decimal values.
 *
 * Aligns both operands to a common scale, then subtracts the unscaled
 * values with 64-bit overflow detection.
 *
 * @param[in]  left   Minuend.
 * @param[in]  right  Subtrahend.
 * @param[out] result Pointer to store the difference; must not be SI32_NULL_PTR,
 *                    else SI32_ERROR_NULL_POINTER is returned.
 * @pre Both operand scales >= 0 (not validated by the function).
 * @warning Scale alignment can overflow if the scale difference exceeds
 *          9 digits.
 * @note The result scale equals max(left.scale, right.scale).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the difference.
 * @post On any error return, *result is unchanged.
 * @req{DEC_005}
 */
si32_error_t si32_dec_sub_f(const si32_decimal_t left, const si32_decimal_t right, si32_decimal_t* const result);

/**
 * @brief Multiply two decimal values.
 *
 * Multiplies the unscaled values using 64-bit widening and sums the
 * scales. The result is not normalised.
 *
 * @param[in]  left   First operand.
 * @param[in]  right  Second operand.
 * @param[out] result Pointer to store the product; must not be SI32_NULL_PTR,
 *                    else SI32_ERROR_NULL_POINTER is returned.
 * @pre Both operand scales >= 0 (not validated by the function).
 * @note The result scale is left.scale + right.scale.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the product.
 * @post On any error return, *result is unchanged.
 * @req{DEC_006}
 */
si32_error_t si32_dec_mul_f(const si32_decimal_t left, const si32_decimal_t right, si32_decimal_t* const result);

/**
 * @brief Divide two decimal values with a specified result scale.
 *
 * Rescales the dividend mantissa by 10^(target_scale - left.scale +
 * right.scale), then performs truncating integer division.
 *
 * @param[in]  left         Dividend.
 * @param[in]  right        Divisor; right.unscaled must not be 0, else
 *                          SI32_ERROR_DIVIDE_BY_ZERO is returned.
 * @param[in]  target_scale Scale of the quotient; must be >= 0, else
 *                          SI32_ERROR_DOMAIN is returned.
 * @param[out] result       Pointer to store the quotient; must not be
 *                          SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @warning The quotient is truncated, not rounded.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_DIVIDE_BY_ZERO, SI32_ERROR_DOMAIN.
 * @post On success, *result contains the quotient.
 * @post On any error return, *result is unchanged.
 * @req{DEC_007}
 */
si32_error_t si32_dec_div_f(const si32_decimal_t left, const si32_decimal_t right, const si32_t target_scale,
                            si32_decimal_t* const result);

/**
 * @brief Round a decimal using banker's rounding (round-half-to-even).
 *
 * Truncates the mantissa to the target scale, then applies banker's
 * rounding: ties (remainder exactly half the divisor) round to the
 * nearest even quotient; other cases round to nearest.
 *
 * @param[in]  value        Input decimal.
 * @param[in]  target_scale Desired scale after rounding; must be >= 0 and
 *                          value.scale - target_scale must not exceed 9,
 *                          else SI32_ERROR_DOMAIN is returned.
 * @param[out] result       Pointer to store the rounded decimal; must not be
 *                          SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains the rounded decimal.
 * @post On any error return, *result is unchanged.
 * @req{DEC_008}
 */
si32_error_t si32_dec_round_bankers_f(const si32_decimal_t value, const si32_t target_scale,
                                      si32_decimal_t* const result);

/**
 * @brief Parse a decimal number from a null-terminated string.
 *
 * Scans sign, integral digits, optional decimal point, and fractional
 * digits. The unscaled value is computed as integral * 10^scale + frac.
 * Rejects trailing non-digit characters with SI32_ERROR_INVALID_FORMAT.
 *
 * @param[in]  text   Input string (e.g., "123.45" or "-0.007"); must be a
 *                    null-terminated decimal string (malformed input returns
 *                    SI32_ERROR_INVALID_FORMAT); must not be SI32_NULL_PTR,
 *                    else SI32_ERROR_NULL_POINTER is returned.
 * @param[out] result Pointer to store the parsed decimal; must not be
 *                    SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @warning Fractional parts longer than 9 digits cause SI32_ERROR_OVERFLOW.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_INVALID_FORMAT.
 * @post On success, *result contains the parsed decimal.
 * @post On any error return, *result is unchanged.
 * @req{DEC_009}
 */
si32_error_t si32_dec_from_str_f(const char* const text, si32_decimal_t* const result);

/**
 * @brief Format a decimal value to a null-terminated string.
 *
 * Decomposes the magnitude into digits, inserts a decimal point at the
 * position indicated by the scale, and prepends a minus sign for negative
 * values. The result is written into the caller-provided buffer.
 *
 * @param[in]  value       Decimal value to format.
 * @param[out] buffer      Output character buffer; must not be SI32_NULL_PTR,
 *                         else SI32_ERROR_NULL_POINTER is returned.
 * @param[in]  buffer_size Size of the output buffer; must be > 1, else
 *                         SI32_ERROR_OVERFLOW is returned.
 * @param[out] written     Pointer to store the number of characters written
 *                         (excluding NUL); must not be SI32_NULL_PTR, else
 *                         SI32_ERROR_NULL_POINTER is returned.
 * @warning Worst-case output requires 23 bytes (e.g.,
 *          "-2147483648.123456789\0").
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW (buffer too small).
 * @post On success, buffer contains the formatted string and *written holds
 *       the character count.
 * @post On any error return, *buffer and *written are unchanged.
 * @req{DEC_010}
 */
si32_error_t si32_dec_to_str_f(const si32_decimal_t value, char* const buffer, const si32_t buffer_size,
                               si32_t* const written);

/**
 * @brief Round a decimal toward negative infinity.
 *
 * Truncates the mantissa to the target scale, then adjusts downward if
 * the original value is negative and has a non-zero fractional remainder.
 *
 * @param[in]  value         Input decimal.
 * @param[in]  target_scale  Desired scale after rounding; must be >= 0 and
 *                           value.scale - target_scale must not exceed 9,
 *                           else SI32_ERROR_DOMAIN is returned.
 * @param[out] result        Pointer to store rounded decimal; must not be
 *                           SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains the rounded decimal.
 * @post On any error return, *result is unchanged.
 * @req{DEC_011}
 */
si32_error_t si32_dec_round_floor_f(const si32_decimal_t value, const si32_t target_scale,
                                    si32_decimal_t* const result);

/**
 * @brief Round a decimal toward positive infinity.
 *
 * Truncates the mantissa to the target scale, then adjusts upward if
 * the original value is positive and has a non-zero fractional remainder.
 *
 * @param[in]  value         Input decimal.
 * @param[in]  target_scale  Desired scale after rounding; must be >= 0 and
 *                           value.scale - target_scale must not exceed 9,
 *                           else SI32_ERROR_DOMAIN is returned.
 * @param[out] result        Pointer to store rounded decimal; must not be
 *                           SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains the rounded decimal.
 * @post On any error return, *result is unchanged.
 * @req{DEC_012}
 */
si32_error_t si32_dec_round_ceil_f(const si32_decimal_t value, const si32_t target_scale, si32_decimal_t* const result);

/**
 * @brief Round a decimal using half-up (round half toward +infinity) semantics.
 *
 * Adjusts the significand to the target scale.  At the midpoint, the result
 * is always rounded toward positive infinity:
 *   - Positive tie: rounds up   (e.g., 1.5  -> 2).
 *   - Negative tie: rounds up   (e.g., -1.5 -> -1, toward +infinity).
 *
 * For non-tie cases the result is equivalent to truncation toward zero when
 * the fractional part is less than half, and rounds away from zero when it
 * exceeds half.
 *
 * @param[in]  value         Input decimal.
 * @param[in]  target_scale  Desired scale after rounding (must be >= 0); must be >= 0
 *                           and value.scale - target_scale must not exceed 9,
 *                           else SI32_ERROR_DOMAIN is returned.
 * @param[out] result        Pointer to store rounded decimal; must not be
 *                           SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains the rounded decimal.
 * @post On any error return, *result is unchanged.
 * @req{DEC_013}
 */
si32_error_t si32_dec_round_half_up_f(const si32_decimal_t value, const si32_t target_scale,
                                      si32_decimal_t* const result);

/**
 * @brief Round a decimal using half-away-from-zero semantics.
 *
 * Rounds the decimal away from zero when the remainder is exactly half.
 * Adjusts the significand to the target scale.
 *
 * @param[in]  value         Input decimal.
 * @param[in]  target_scale  Desired scale after rounding; must be >= 0 and
 *                           value.scale - target_scale must not exceed 9,
 *                           else SI32_ERROR_DOMAIN is returned.
 * @param[out] result        Pointer to store rounded decimal; must not be
 *                           SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains the rounded decimal.
 * @post On any error return, *result is unchanged.
 * @req{DEC_014}
 */
si32_error_t si32_dec_round_half_away_f(const si32_decimal_t value, const si32_t target_scale,
                                        si32_decimal_t* const result);

/**
 * @brief Multiply a decimal by 10^exponent.
 *
 * Shifts the decimal point by adjusting the scale. For positive exponents,
 * reduces the scale (multiplying the mantissa by a power of 10 if the new
 * scale would go negative). For negative exponents, increases the scale.
 *
 * @param[in]  value      Input decimal.
 * @param[in]  exponent   Base-10 exponent.
 * @param[out] result     Pointer to store scaled decimal; must not be
 *                        SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @pre value.scale >= 0 (not validated by the function).
 * @warning Positive exponent can cause mantissa overflow when the
 *          resulting scale goes negative.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the scaled decimal.
 * @post On any error return, *result is unchanged.
 * @req{DEC_015}
 */
si32_error_t si32_dec_mul_pow10_f(const si32_decimal_t value, const si32_t exponent, si32_decimal_t* const result);

/**
 * @brief Compute tax amount from a net amount and basis-point rate.
 *
 * Computes net.unscaled * bps / 10000 using 64-bit widening. The result
 * inherits the net operand's scale.
 *
 * @param[in]  net     Net/base amount.
 * @param[in]  bps     Tax rate in basis points.
 * @param[out] result  Pointer to store tax amount; must not be SI32_NULL_PTR,
 *                     else SI32_ERROR_NULL_POINTER is returned.
 * @pre net.scale >= 0 (not validated by the function).
 * @note The division truncates; use a rounding step if exact tax
 *       computation is needed.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the tax amount.
 * @post On any error return, *result is unchanged.
 * @req{DEC_016}
 */
si32_error_t si32_dec_tax_bps_f(const si32_decimal_t net, const si32_t bps, si32_decimal_t* const result);

/**
 * @brief Compute simple interest from principal, rate, and periods.
 *
 * Computes principal.unscaled * rate_bps * periods / 10000 using 64-bit
 * widening. The result inherits the principal's scale.
 *
 * @param[in]  principal   Principal amount.
 * @param[in]  rate_bps    Interest rate in basis points per period.
 * @param[in]  periods     Number of periods.
 * @param[out] result      Pointer to store interest amount; must not be
 *                         SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @pre principal.scale >= 0 (not validated by the function).
 * @note Uses simple (non-compound) interest. The division truncates.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the interest amount.
 * @post On any error return, *result is unchanged.
 * @req{DEC_017}
 */
si32_error_t si32_dec_interest_simple_f(const si32_decimal_t principal, const si32_t rate_bps, const si32_t periods,
                                        si32_decimal_t* const result);

/**
 * @brief Compare two decimal values.
 *
 * Aligns both operands to a common scale and compares the unscaled values.
 *
 * @param[in]  left    First decimal value.
 * @param[in]  right   Second decimal value.
 * @param[out] result  Pointer to store comparison result
 *                     (SI32_LESS, SI32_EQUAL, or SI32_GREATER); must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @pre left.scale >= 0 and right.scale >= 0 (not validated by the function).
 * @warning Scale alignment can overflow if the scale difference exceeds
 *          9 digits.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW
 *         (when scale alignment overflows).
 * @post On success, *result contains the comparison result.
 * @post On any error return, *result is unchanged.
 * @req{DEC_018}
 */
si32_error_t si32_dec_compare_f(const si32_decimal_t left, const si32_decimal_t right, si32_comparison_t* const result);

/**
 * @brief Compute absolute value of a decimal.
 *
 * Negates the mantissa if it is negative via 64-bit widening.
 *
 * @param[in]  value   Input decimal.
 * @param[out] result  Pointer to store absolute value; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @warning Returns SI32_ERROR_OVERFLOW if the mantissa is INT32_MIN
 *          (cannot be negated).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the absolute value.
 * @post On any error return, *result is unchanged.
 * @req{DEC_019}
 */
si32_error_t si32_dec_abs_f(const si32_decimal_t value, si32_decimal_t* const result);

/**
 * @brief Negate a decimal value.
 *
 * Negates the mantissa via 64-bit widening.
 *
 * @param[in]  value   Input decimal.
 * @param[out] result  Pointer to store negated value; must not be
 *                     SI32_NULL_PTR, else SI32_ERROR_NULL_POINTER is returned.
 * @warning Returns SI32_ERROR_OVERFLOW if the mantissa is INT32_MIN
 *          (cannot be negated).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the negated value.
 * @post On any error return, *result is unchanged.
 * @req{DEC_020}
 */
si32_error_t si32_dec_neg_f(const si32_decimal_t value, si32_decimal_t* const result);

/** @} */

#endif /* SI32_DECIMAL_H */
