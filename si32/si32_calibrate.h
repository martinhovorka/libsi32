// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_calibrate.h
 * @brief Sensor calibration and signal conditioning primitives.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Covers the calibration transforms that appear in almost every embedded
 * sensor chain: polynomial evaluation, two-point linear scaling, piece-wise
 * linear lookup tables, dead-band compensation, ADC-to-engineering-unit
 * conversion, and thermistor (NTC/PTC) linearization.
 *
 * All functions:
 *  - are pure (no side effects, no global state).
 *  - operate entirely on 32-bit integers or Q16 fixed-point values.
 *  - are safe against NULL pointer dereference.
 *  - do not use dynamic memory or floating-point arithmetic.
 *
 * Q16 note: Q15.16 format -- 1.0 is represented as 65536.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_CALIBRATE_H
#define SI32_CALIBRATE_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup calibrate Sensor Calibration and Signal Conditioning
 *  @brief Polynomial evaluation, 2-point scaling, piecewise linear tables,
 *         ADC-to-engineering-unit conversion, and thermistor linearization.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_fixed.h
 *  @see si32_range.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                      | Effect                                      | Detection                               | Mitigation                         |
 *  |-----------------------------------|---------------------------------------------|-----------------------------------------|------------------------------------|
 *  | Calibration table out of order    | Piecewise interpolation gives wrong segment | None -- caller must ensure monotonicity | Operational precondition           |
 *  | Polynomial coefficient overflow   | Intermediate product exceeds 64 bits        | Horner evaluation with overflow guard   | Return SI32_ERROR_OVERFLOW         |
 *  | NULL pointer passed               | No calibration applied                      | NULL check at entry                     | Return SI32_ERROR_NULL_POINTER     |
 *  | Extrapolation beyond table bounds | Unbounded output growth                     | Clamp to first/last segment             | Return SI32_ERROR_OUT_OF_RANGE     |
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
 *  - CHAR_BIT == 8: required for correct type-width interpretation.
 *  - Compiler flags: -std=c99 -Wall -Wextra -Werror -Wconversion -Wsign-conversion.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Evaluate a polynomial using Horner's method (integer arithmetic).
 *
 * Computes P(x) = c[0] + x*(c[1] + x*(c[2] + ... )) where:
 *   - @p x       is the input value (plain integer or Q16 depending on coefficients).
 *   - @p coeffs  are the polynomial coefficients in ascending power order
 *                (coeffs[0] = constant term, coeffs[degree] = leading coefficient).
 *   - @p degree  is the polynomial degree (number of coefficients = degree + 1).
 *
 * Intermediate products are computed with 64-bit arithmetic and shifted back.
 * @p shift specifies how many bits to right-shift the final accumulated result
 * (applied once after all Horner iterations; e.g. 16 for Q16, 0 for integer coefficients).
 *
 * @param[in]  x        Input variable.
 * @param[in]  coeffs   Coefficient array [c0, c1, ..., cn]; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[in]  degree   Polynomial degree; if degree < 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[in]  shift    Post-multiplication right shift; if shift < 0 or shift > 31, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result   Pointer to store the evaluated polynomial value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(degree).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the evaluated polynomial value.
 * @post On any error return, *result is unchanged.
 * @req{CAL_001}
 */
si32_error_t si32_cal_poly_eval_f(const si32_t x, const si32_t* const coeffs, const si32_t degree, const si32_t shift,
                                  si32_t* const result);

/**
 * @brief Two-point linear scaling (sensor offset + gain correction).
 *
 * Maps a raw sensor value from one range to another using two known
 * calibration points (raw_lo -> out_lo, raw_hi -> out_hi).
 * Equivalent to y = out_lo + (x - raw_lo) * (out_hi - out_lo) / (raw_hi - raw_lo).
 *
 * The output is not clamped; values outside the calibration range are
 * extrapolated linearly.
 *
 * @param[in]  raw      Raw sensor reading.
 * @param[in]  raw_lo   Raw value corresponding to the low calibration point.
 * @param[in]  raw_hi   Raw value corresponding to the high calibration point;
 *                      if raw_hi == raw_lo, returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @param[in]  out_lo   Calibrated output at raw_lo.
 * @param[in]  out_hi   Calibrated output at raw_hi.
 * @param[out] result   Pointer to store the calibrated output; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result contains the calibrated output.
 * @post On any error return, *result is unchanged.
 * @req{CAL_002}
 */
si32_error_t si32_cal_linear_2pt_f(const si32_t raw, const si32_t raw_lo, const si32_t raw_hi, const si32_t out_lo,
                                   const si32_t out_hi, si32_t* const result);

/**
 * @brief Q16 two-point linear scaling.
 *
 * Identical to si32_cal_linear_2pt_f but all values are expressed in
 * Q15.16 fixed-point.  Suitable when raw readings and calibration points
 * are fractional (e.g. normalized ADC values).
 *
 * @param[in]  raw_q16    Raw sensor reading in Q16.
 * @param[in]  raw_lo_q16 Raw value at the low calibration point in Q16.
 * @param[in]  raw_hi_q16 Raw value at the high calibration point in Q16
 *                        (must differ from raw_lo_q16).
 * @param[in]  out_lo_q16 Calibrated output at raw_lo in Q16.
 * @param[in]  out_hi_q16 Calibrated output at raw_hi in Q16.
 * @param[out] result_q16 Pointer to store the calibrated output in Q16; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result_q16 contains the calibrated Q16 output.
 * @post On any error return, *result_q16 is unchanged.
 * @req{CAL_003}
 */
si32_error_t si32_cal_linear_2pt_q16_f(const si32_t raw_q16, const si32_t raw_lo_q16, const si32_t raw_hi_q16,
                                       const si32_t out_lo_q16, const si32_t out_hi_q16, si32_t* const result_q16);

/**
 * @brief Apply fixed offset and gain correction to a raw reading.
 *
 * Computes: result = (raw + offset) * gain_q16 / 65536
 *
 * @param[in]  raw       Raw sensor reading.
 * @param[in]  offset    Additive offset correction (raw + offset before gain).
 * @param[in]  gain_q16  Multiplicative gain in Q16 (65536 = 1.0).
 * @param[out] result    Pointer to store the corrected value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the offset- and gain-corrected value.
 * @post On any error return, *result is unchanged.
 * @req{CAL_004}
 */
si32_error_t si32_cal_offset_gain_q16_f(const si32_t raw, const si32_t offset, const si32_t gain_q16,
                                        si32_t* const result);

/**
 * @brief Piecewise-linear interpolation from a lookup table.
 *
 * Given parallel arrays @p xs (breakpoints, must be strictly monotonically
 * increasing) and @p ys (corresponding outputs), interpolates linearly
 * between the surrounding pair.  Values outside the table range are clamped
 * to the first or last output.
 *
 * @param[in]  x       Input value.
 * @param[in]  xs      Breakpoint array (must be strictly monotonically increasing); if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER; if not strictly increasing, returns SI32_ERROR_DOMAIN.
 * @param[in]  ys      Corresponding output values; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @param[in]  count   Number of breakpoint-output pairs; if count < 2, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result  Pointer to store the interpolated output; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @note Complexity: O(count).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_DOMAIN, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, *result contains the interpolated output.
 * @post On any error return, *result is unchanged.
 * @req{CAL_001}
 */
si32_error_t si32_cal_piecewise_linear_f(const si32_t x, const si32_t* const xs, const si32_t* const ys,
                                         const si32_t count, si32_t* const result);

/**
 * @brief Convert ADC counts to millivolts.
 *
 * result = (raw * vref_mv) / (2^bits)
 *
 * Supports 8-, 10-, 12-, 14-, and 16-bit ADCs.
 *
 * @param[in]  raw      Raw ADC reading; must be in [0, 2^bits - 1]
 *                      (returns SI32_ERROR_INVALID_ARGUMENT if out of range).
 * @param[in]  vref_mv  ADC reference voltage in millivolts; if vref_mv <= 0, returns SI32_ERROR_DOMAIN.
 * @param[in]  bits     ADC resolution in bits; if bits < 1 or bits > 30, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result   Pointer to store the voltage in millivolts; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT, SI32_ERROR_DOMAIN.
 * @post On success, *result contains the voltage in millivolts.
 * @post On any error return, *result is unchanged.
 * @req{CAL_001}
 */
si32_error_t si32_cal_adc_to_mv_f(const si32_t raw, const si32_t vref_mv, const si32_t bits, si32_t* const result);

/**
 * @brief Compute NTC thermistor resistance from an ADC ratiometric reading.
 *
 * Implements the voltage-divider formula for a thermistor connected between
 * VCC and the ADC pin with a fixed pull-up resistor R_ref:
 *   V_pin = VCC * raw / (2^bits)
 *   R_ntc = R_ref * V_pin / (VCC - V_pin)
 *         = R_ref * raw / (full_scale - raw)
 *
 * @param[in]  raw       Raw ADC reading; if raw >= full_scale, returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @param[in]  full_scale Full-scale ADC value (2^bits - 1); if full_scale <= 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[in]  r_ref_ohm Pull-up/pull-down resistor value in ohms; if r_ref_ohm <= 0, returns SI32_ERROR_DOMAIN.
 * @param[out] result    Pointer to store the computed thermistor resistance in ohms; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_DIVIDE_BY_ZERO, SI32_ERROR_DOMAIN.
 * @post On success, *result contains the thermistor resistance in ohms.
 * @post On any error return, *result is unchanged.
 * @req{CAL_001}
 */
si32_error_t si32_cal_ntc_resistance_f(const si32_t raw, const si32_t full_scale, const si32_t r_ref_ohm,
                                       si32_t* const result);

/**
 * @brief Simplified Steinhart-Hart NTC temperature estimation (Kelvin * 10).
 *
 * Approximates temperature from resistance using the simplified B-parameter
 * (beta) model:
 *   1/T = 1/T_nominal + (1/B) * ln(R / R_nominal)
 *
 * This implementation uses a pre-computed integer approximation table
 * (supplied as @p ln_lut) that maps resistance to ln(R / R_nominal) * 1000
 * (scaled integer), avoiding floating-point.  The B parameter is supplied
 * pre-scaled.
 *
 * Returns temperature in units of 0.1 K (deciKelvin).
 *
 * @param[in]  r_ohm       Measured thermistor resistance in ohms; if r_ohm <= 0, returns SI32_ERROR_DOMAIN.
 * @param[in]  t_nom_dk    Nominal temperature in deciKelvin (2981 ~= 25 degC).
 * @param[in]  r_nom_ohm   Nominal resistance at @p t_nom_dk in ohms; if r_nom_ohm <= 0, returns SI32_ERROR_DIVIDE_BY_ZERO.
 * @param[in]  b_param     Beta parameter (typical 3000-5000 K); if b_param <= 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result_dk   Pointer to store temperature in deciKelvin; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT,
 *         SI32_ERROR_DIVIDE_BY_ZERO, SI32_ERROR_DOMAIN.
 * @post On success, *result_dk contains the temperature in deciKelvin.
 * @post On any error return, *result_dk is unchanged.
 * @req{CAL_001}
 */
si32_error_t si32_cal_ntc_beta_f(const si32_t r_ohm, const si32_t t_nom_dk, const si32_t r_nom_ohm,
                                 const si32_t b_param, si32_t* const result_dk);

/**
 * @brief Apply dead-band compensation to an actuator command.
 *
 * Below the dead-band threshold (|value| < |dead_half|), outputs 0.
 * Above the dead-band, shifts the value toward zero by dead_half,
 * preserving the sign.  This compensates for mechanical play or
 * electrical dead-zones in actuators.
 *
 * @param[in]  value      Raw command value.
 * @param[in]  dead_half  Half the dead-band width; if dead_half < 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result     Pointer to store the dead-band compensated value; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the dead-band compensated value.
 * @post On any error return, *result is unchanged.
 * @req{CAL_001}
 */
si32_error_t si32_cal_deadband_compensate_f(const si32_t value, const si32_t dead_half, si32_t* const result);

/**
 * @brief Validate that a calibration value is within an expected range.
 *
 * Returns SI32_TRUE if lo <= value <= hi.  Used during startup self-tests
 * to verify that calibration constants stored in NVM have not been corrupted.
 *
 * @param[in] value  Calibration constant to validate.
 * @param[in] lo     Minimum acceptable value (inclusive).
 * @param[in] hi     Maximum acceptable value (inclusive).
 * @return SI32_TRUE if `lo <= value <= hi`; SI32_FALSE if the value is outside the range or if `lo > hi`.
 * @req{CAL_001}
 */
SI32_ATTR_CONST si32_bool_t si32_cal_param_plausible_f(const si32_t value, const si32_t lo, const si32_t hi);

/**
 * @brief Hysteretic calibration switch -- select between two calibration modes.
 *
 * Switches between two calibration maps (e.g. cold-start vs. warm-start,
 * or low-range vs. high-range) using a hysteretic input trigger to prevent
 * rapid toggling near the boundary.  Returns SI32_TRUE if the high-range
 * map shall be active.
 *
 * @param[in]  input      Scheduling input value.
 * @param[in]  current    Current active mode: SI32_TRUE = high, SI32_FALSE = low.
 * @param[in]  lo_thresh  Low threshold (switch to low below this).
 * @param[in]  hi_thresh  High threshold (switch to high above this; must be > lo_thresh).
 * @param[out] result     Pointer to store the new active mode; if SI32_NULL_PTR, returns SI32_ERROR_NULL_POINTER.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, *result == SI32_TRUE or *result == SI32_FALSE.
 * @post On any error return, *result is unchanged.
 * @req{CAL_001}
 */
si32_error_t si32_cal_map_select_hysteresis_f(const si32_t input, const si32_bool_t current, const si32_t lo_thresh,
                                              const si32_t hi_thresh, si32_bool_t* const result);

/** @} */

#endif /* SI32_CALIBRATE_H */
