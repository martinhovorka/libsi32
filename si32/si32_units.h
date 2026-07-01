// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_units.h
 * @brief Physical-unit conversions: temperature, pressure, length, and plausibility checks.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Physical-unit conversion functions for temperature, pressure,
 * length, and speed quantities commonly encountered in embedded
 * sensor systems.  This header provides operations to:
 *
 *  - convert Celsius to/from Fahrenheit and Kelvin;
 *  - convert Pascals to/from PSI and bar;
 *  - convert millimetres to/from inches;
 *  - convert kilometres to/from miles;
 *  - convert km/h to mph and mph to mm/s;
 *  - perform plausibility checks on converted values;
 *  - assert unit-tag consistency for tagged measurements.
 *
 * Conversions use pre-computed integer scale factors and si32_i64_t
 * widening to avoid truncation and overflow in intermediate products.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_UNITS_H
#define SI32_UNITS_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup units Units, Scaling, and Calibration
 *  @brief Engineering scaling helpers, calibration, and plausibility checks.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_dimunits.h
 *  @see si32_convert.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                                                                        | Effect                                    | Detection                           | Mitigation                               |
 *  |-------------------------------------------------------------------------------------|-------------------------------------------|-------------------------------------|------------------------------------------|
 *  | Wrong conversion direction applied                                                  | Inverse scaling (e.g., C-to-F vs F-to-C) | Explicit directional function names | Unit test round-trip conversions         |
 *  | NULL pointer passed                                                                 | No unit conversion performed              | NULL check at entry                 | Return SI32_ERROR_NULL_POINTER           |
 *  | Physical temperature below absolute zero                                            | Invalid temperature value                 | Domain check at entry               | Return SI32_ERROR_DOMAIN                 |
 *  | Exponent out of valid range or insufficient calibration points                      | Out-of-range computation                  | Range check at entry                | Return SI32_ERROR_OUT_OF_RANGE           |
 *  | Zero denominator (period, frequency, or coincident calibration points)              | Division by zero                          | Denominator check at entry          | Return SI32_ERROR_DIVIDE_BY_ZERO         |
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
 *  - Integer width: CHAR_BIT == 8.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Scale a value by parts-per-million (PPM).
 *
 * Computes value + value * ppm / 1000000 using 64-bit intermediate.
 *
 * @param[in]  value  Base value.
 * @param[in]  ppm    Parts-per-million offset (positive or negative).
 * @param[out] result Pointer to store value + value * ppm / 1000000.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_001}
 */
si32_error_t si32_uni_ppm_scale_f(const si32_t value, const si32_t ppm, si32_t* const result);

/**
 * @brief Scale a value by parts-per-billion (PPB).
 *
 * Computes value + value * ppb / 1000000000 using 64-bit intermediate.
 *
 * @param[in]  value  Base value.
 * @param[in]  ppb    Parts-per-billion offset.
 * @param[out] result Pointer to store value + value * ppb / 1000000000.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_002}
 */
si32_error_t si32_uni_ppb_scale_f(const si32_t value, const si32_t ppb, si32_t* const result);

/**
 * @brief Scale a value by basis points (1 bps = 0.01%).
 *
 * Computes value + value * bps / 10000 using 64-bit intermediate.
 *
 * @param[in]  value  Base value.
 * @param[in]  bps    Basis points offset.
 * @param[out] result Pointer to store value + value * bps / 10000.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_003}
 */
si32_error_t si32_uni_bps_scale_f(const si32_t value, const si32_t bps, si32_t* const result);

/**
 * @brief Multiply a value by 10^exponent.
 *
 * Iteratively multiplies (positive exponent) or divides (negative
 * exponent) by 10.
 *
 * @param[in]  value    Base value.
 * @param[in]  exponent Power of ten (positive = multiply, negative = divide).
 * @param[out] result   Pointer to store the scaled value.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_004}
 */
si32_error_t si32_uni_scale_pow10_f(const si32_t value, const si32_t exponent, si32_t* const result);

/**
 * @brief Multiply a value by 2^exponent (shift).
 *
 * Left-shifts for positive exponent, right-shifts for negative.
 * Validates that the shift amount is within [0, 31].
 *
 * @param[in]  value    Base value.
 * @param[in]  exponent Power of two (positive = left shift, negative = right shift).
 * @param[out] result   Pointer to store the scaled value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_005}
 */
si32_error_t si32_uni_scale_pow2_f(const si32_t value, const si32_t exponent, si32_t* const result);

/**
 * @brief Apply a linear calibration: result = raw * gain_q16 / 65536 + offset.
 *
 * Multiplies raw by the Q16 gain using a 64-bit intermediate, then
 * adds offset.
 *
 * @param[in]  raw      Raw sensor reading.
 * @param[in]  gain_q16 Gain factor in Q16 fixed-point.
 * @param[in]  offset   Additive offset.
 * @param[out] result   Pointer to store the calibrated value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_006}
 */
si32_error_t si32_uni_calibrate_linear_f(const si32_t raw, const si32_t gain_q16, const si32_t offset,
                                         si32_t* const result);

/**
 * @brief Two-point linear calibration (Q16 output).
 *
 * Linearly interpolates: phys0 + (raw - raw0) * (phys1 - phys0) / (raw1 - raw0)
 * using 64-bit intermediates for the multiplication.
 *
 * @param[in]  raw        Raw sensor reading.
 * @param[in]  raw0       First calibration raw point.
 * @param[in]  phys0_q16  First calibration physical value (Q16).
 * @param[in]  raw1       Second calibration raw point.
 * @param[in]  phys1_q16  Second calibration physical value (Q16).
 * @param[out] result_q16 Pointer to store the interpolated physical value (Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_007}
 */
si32_error_t si32_uni_calibrate_two_point_q16_f(const si32_t raw, const si32_t raw0, const si32_t phys0_q16,
                                                const si32_t raw1, const si32_t phys1_q16, si32_t* const result_q16);

/**
 * @brief Piecewise-linear calibration using matched raw/physical arrays.
 *
 * Searches sorted raw_points for the segment containing raw, then
 * linearly interpolates between the two bracketing calibration points.
 *
 * @param[in]  raw_points  Sorted array of raw calibration points.
 * @param[in]  phys_points Corresponding physical values.
 * @param[in]  count       Number of calibration points (at least 2).
 * @param[in]  raw         Raw sensor reading to calibrate.
 * @param[out] result      Pointer to store the calibrated value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @note Complexity: O(n) where n is the breakpoint count.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_008}
 */
si32_error_t si32_uni_calibrate_piecewise_f(const si32_t* const raw_points, const si32_t* const phys_points,
                                            const si32_t count, const si32_t raw, si32_t* const result);

/**
 * @brief Check whether the rate of change between two samples is within a limit.
 *
 * Returns SI32_TRUE when |current - previous| <= limit.
 *
 * @param[in] previous Previous sample value.
 * @param[in] current  Current sample value.
 * @param[in] limit    Maximum allowed absolute change.
 * @return SI32_TRUE if |current - previous| <= limit, SI32_FALSE otherwise.
 * @req{UNI_009}
 */
SI32_ATTR_CONST si32_bool_t si32_uni_rate_of_change_ok_f(const si32_t previous, const si32_t current,
                                                         const si32_t limit);

/**
 * @brief Check whether a value is within a plausibility window with tolerance.
 *
 * Returns SI32_TRUE when |value - expected| <= tolerance.
 *
 * @param[in] value     Value to check.
 * @param[in] minimum   Lower plausibility bound.
 * @param[in] maximum   Upper plausibility bound.
 * @param[in] tolerance Additional margin beyond [minimum, maximum].
 * @return SI32_TRUE if value is within [minimum - tolerance, maximum + tolerance], SI32_FALSE otherwise.
 * @req{UNI_010}
 */
SI32_ATTR_CONST si32_bool_t si32_uni_plausibility_window_f(const si32_t value, const si32_t minimum,
                                                           const si32_t maximum, const si32_t tolerance);

/**
 * @brief Convert integer percent to Q16 fractional form.
 *
 * Converts an integer percentage to its Q16 fixed-point fraction:
 * result = percent * 65536 / 100.
 *
 * @param[in]  percent      Percentage value in [0, 100] or wider caller-defined range.
 * @param[out] result_q16   Pointer to store percent / 100 in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_011}
 */
si32_error_t si32_uni_percent_to_q16_f(const si32_t percent, si32_t* const result_q16);

/**
 * @brief Convert a Q16 fraction to integer percent.
 *
 * Converts a Q16 fixed-point fraction back to an integer percentage:
 * result = value * 100 / 65536.
 *
 * @param[in]  value_q16  Fractional value in Q16.
 * @param[out] result     Pointer to store integer percent.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_012}
 */
si32_error_t si32_uni_q16_to_percent_f(const si32_t value_q16, si32_t* const result);

/**
 * @brief Convert kilometres per hour to millimetres per second.
 *
 * Multiplies by 1000000/3600 using integer arithmetic.
 *
 * @param[in]  speed_kmh  Speed in km/h.
 * @param[out] result     Pointer to store speed in mm/s.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_013}
 */
si32_error_t si32_uni_kmh_to_mmps_f(const si32_t speed_kmh, si32_t* const result);

/**
 * @brief Convert millimetres per second to kilometres per hour in Q16.
 *
 * Converts speed in millimeters per second to Q16 kilometers per hour:
 * result = speed_mmps * 65536 * 3600 / 1000000.
 *
 * @param[in]  speed_mmps   Speed in mm/s.
 * @param[out] result_q16   Pointer to store speed in km/h, Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_014}
 */
si32_error_t si32_uni_mmps_to_kmh_q16_f(const si32_t speed_mmps, si32_t* const result_q16);

/**
 * @brief Convert revolutions per minute to radians per second in Q16.
 *
 * Converts rotational speed in RPM to Q16 angular velocity in radians
 * per second: result = rpm * 2 * pi * 65536 / 60.
 *
 * @param[in]  rpm         Rotational speed in revolutions per minute.
 * @param[out] result_q16  Pointer to store angular speed in rad/s, Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_015}
 */
si32_error_t si32_uni_rpm_to_q16_rad_per_s_f(const si32_t rpm, si32_t* const result_q16);

/**
 * @brief Convert angular speed in Q16 rad/s to integer RPM.
 *
 * Converts Q16 angular velocity in radians per second to integer RPM:
 * result = omega_q16 * 60 / (2 * pi * 65536).
 *
 * @param[in]  omega_q16  Angular speed in rad/s, Q16.
 * @param[out] result     Pointer to store RPM.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_016}
 */
si32_error_t si32_uni_q16_rad_per_s_to_rpm_f(const si32_t omega_q16, si32_t* const result);

/**
 * @brief Convert degrees Celsius to Kelvin with range checking.
 *
 * Adds 27315 (273.15 K offset in centi-degrees). Rejects values
 * below absolute zero.
 *
 * @param[in]  celsius  Temperature in centi-degrees Celsius (0.01 degC units).
 * @param[out] result   Pointer to store temperature in centi-Kelvin (0.01 K units).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_017}
 */
si32_error_t si32_uni_celsius_to_kelvin_checked_f(const si32_t celsius, si32_t* const result);

/**
 * @brief Convert Kelvin to degrees Celsius with range checking.
 *
 * Subtracts 27315. Rejects negative Kelvin values.
 *
 * @param[in]  kelvin  Temperature in centi-Kelvin (0.01 K units).
 * @param[out] result  Pointer to store temperature in centi-degrees Celsius (0.01 degC units).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_018}
 */
si32_error_t si32_uni_kelvin_to_celsius_checked_f(const si32_t kelvin, si32_t* const result);

/**
 * @brief Convert a period in milliseconds to frequency in Hz, Q16.
 *
 * Converts a period in milliseconds to Q16 frequency in hertz:
 * result = 1000 * 65536 / period_ms.
 *
 * @param[in]  period_ms    Period in milliseconds.
 * @param[out] result_q16   Pointer to store frequency in Hz, Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_019}
 */
si32_error_t si32_uni_ms_to_hz_q16_f(const si32_t period_ms, si32_t* const result_q16);

/**
 * @brief Convert frequency in hertz to period in microseconds.
 *
 * Computes 1000000 / freq_hz (integer division).
 *
 * @param[in]  freq_hz  Frequency in hertz.
 * @param[out] result   Pointer to store period in microseconds.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_020}
 */
si32_error_t si32_uni_hz_to_period_us_f(const si32_t freq_hz, si32_t* const result);

/**
 * @brief Convert acceleration in milli-g to m/s^2 in Q16.
 *
 * Converts acceleration in milli-g to Q16 m/s^2 using the standard
 * gravity constant: result = mg * 9.80665 * 65536 / 1000.
 *
 * @param[in]  mg          Acceleration in milli-g.
 * @param[out] result_q16  Pointer to store acceleration in m/s^2, Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_021}
 */
si32_error_t si32_uni_mg_to_q16_ms2_f(const si32_t mg, si32_t* const result_q16);

/**
 * @brief Convert acceleration in Q16 m/s^2 to milli-g.
 *
 * Converts Q16 acceleration in m/s^2 back to integer milli-g:
 * result = accel_q16 * 1000 / (9.80665 * 65536).
 *
 * @param[in]  accel_q16  Acceleration in m/s^2, Q16.
 * @param[out] result     Pointer to store acceleration in milli-g.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_022}
 */
si32_error_t si32_uni_q16_ms2_to_mg_f(const si32_t accel_q16, si32_t* const result);

/**
 * @brief Convert Pascals to millibars.
 *
 * 1 mbar = 100 Pa, so result = value_pa / 100 (integer division).
 *
 * @param[in]  value_pa   Pressure in Pascals.
 * @param[out] result     Pointer to store pressure in millibars.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_023}
 */
si32_error_t si32_uni_pa_to_mbar_f(const si32_t value_pa, si32_t* const result);

/**
 * @brief Convert millibars to Pascals.
 *
 * 1 mbar = 100 Pa, so result = value_mbar x 100.
 *
 * @param[in]  value_mbar  Pressure in millibars.
 * @param[out] result      Pointer to store pressure in Pascals.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_024}
 */
si32_error_t si32_uni_mbar_to_pa_f(const si32_t value_mbar, si32_t* const result);

/**
 * @brief Convert miles per hour to millimetres per second.
 *
 * 1 mph = 1609.344 mm/s ~= 1609 mm/s (rounded).  Overflow is detected.
 *
 * @param[in]  speed_mph  Speed in miles per hour.
 * @param[out] result     Pointer to store speed in mm/s.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_025}
 */
si32_error_t si32_uni_mph_to_mmps_f(const si32_t speed_mph, si32_t* const result);

/**
 * @brief Convert Celsius (in 0.01 degC) to Fahrenheit (in 0.01 degF).
 *
 * Applies F = C * 9/5 + 32 with inputs and outputs in centi-degrees
 * (e.g. 2500 -> 25.00 degC -> 7700 -> 77.00 degF).
 *
 * @param[in]  celsius_c100   Temperature in 0.01 degC.
 * @param[out] result         Pointer to store temperature in 0.01 degF.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_026}
 */
si32_error_t si32_uni_celsius_to_fahrenheit_f(const si32_t celsius_c100, si32_t* const result);

/**
 * @brief Convert Fahrenheit (in 0.01 degF) to Celsius (in 0.01 degC).
 *
 * Applies C = (F - 32) * 5/9 with inputs and outputs in centi-degrees.
 *
 * @param[in]  fahrenheit_f100  Temperature in 0.01 degF.
 * @param[out] result           Pointer to store temperature in 0.01 degC.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{UNI_027}
 */
si32_error_t si32_uni_fahrenheit_to_celsius_f(const si32_t fahrenheit_f100, si32_t* const result);

/** @} */

#endif /* SI32_UNITS_H */
