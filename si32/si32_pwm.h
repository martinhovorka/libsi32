// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_pwm.h
 * @brief PWM duty-cycle computation, dead-time insertion, and frequency calculation.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Integer PWM timing computation for motor drives, power converters,
 * and LED dimming.  This header provides operations to:
 *
 *  - compute timer compare values from duty-cycle permille and period;
 *  - insert dead-time gaps for complementary half-bridge outputs;
 *  - derive switching frequency from timer period and clock;
 *  - compute center-aligned (symmetric) PWM timing pairs;
 *  - generate complementary channel pairs with dead-time;
 *  - map 3-phase BLDC hall-sensor patterns to sector indices;
 *  - step a soft-start ramp toward target duty cycle;
 *  - compute phase-shift offsets for interleaved converters.
 *
 * Duty cycles are expressed in permille (0-1000) where 1000 = 100%
 * on-time.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_PWM_H
#define SI32_PWM_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup pwm PWM and Actuator Control
 *  @brief Duty-cycle computation, dead-time guarding, servo pulse mapping,
 *         BLDC commutation, and prescaler selection for PWM-based actuators.
 *
 *  All functions operate on integer timer counts.  Fractional quantities
 *  use Q16 fixed-point (65536 = 1.0) unless the parameter name or
 *  documentation specifies otherwise.
 *
 *  @par Dead-time safety
 *  Incorrect dead-time computation can cause shoot-through in half-bridge
 *  stages -- a safety-critical hardware failure mode.  Use
 *  si32_pwm_deadtime_guard_ok_f() before loading shadow registers.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_embedded.h
 *  @see si32_control.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                   | Effect                            | Detection                                                  | Mitigation                       |
 *  |--------------------------------|-----------------------------------|------------------------------------------------------------|----------------------------------|
 *  | Duty cycle exceeds 100%        | Actuator driven beyond safe limit | Duty clamp to [0, period]                                  | Saturate at maximum duty         |
 *  | Dead-time computation overflow | Overlap in H-bridge drive         | Result clamped to 0 if negative (shoot-through protection) | Clamp result to 0                |
 *  | NULL pointer passed            | No PWM value computed             | NULL check at entry                                        | Return SI32_ERROR_NULL_POINTER   |
 *  | Frequency divisor zero         | Division by zero in period calc   | Divisor check at entry                                     | Return SI32_ERROR_DIVIDE_BY_ZERO |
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
 * @brief Convert a Q16 fraction to timer compare ticks (duty cycle).
 *
 * Computes @p period * @p fraction_q16 / 65536, which maps a normalized
 * duty fraction in [0, 65536] to a tick count in [0, @p period].
 *
 * @param[in]  period       Timer auto-reload register value (must be > 0).
 * @param[in]  fraction_q16 Duty fraction in Q16 (0 = 0%, 65536 = 100%).
 * @param[out] result       Pointer to store the duty tick count in [0, period].
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre period > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_001}
 */
si32_error_t si32_pwm_duty_from_fraction_q16_f(const si32_t period, const si32_t fraction_q16, si32_t* const result);

/**
 * @brief Convert timer compare ticks to a Q16 duty fraction.
 *
 * Computes @p duty * 65536 / @p period.
 *
 * @param[in]  period  Timer auto-reload register value (must be > 0).
 * @param[in]  duty    Compare register value (must be in [0, period]).
 * @param[out] result  Pointer to store the Q16 fraction in [0, 65536].
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre period > 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_002}
 */
si32_error_t si32_pwm_fraction_from_duty_q16_f(const si32_t period, const si32_t duty, si32_t* const result);

/**
 * @brief Verify that complementary PWM duties do not produce shoot-through.
 *
 * Checks the invariant:
 *   @p duty_high + @p duty_low + 2 * @p deadtime <= @p period
 *
 * A violation means the high- and low-side switch ON-times would overlap
 * even after inserting the dead-time blank, causing simultaneous conduction.
 *
 * @param[in] duty_high High-side compare tick count.
 * @param[in] duty_low  Low-side compare tick count.
 * @param[in] period    Timer auto-reload register value (must be > 0).
 * @param[in] deadtime  Dead-time blank in ticks (must be >= 0).
 * @return SI32_TRUE if the configuration is safe, SI32_FALSE if shoot-through
 *         could occur or if period <= 0.
 * @req{PWM_003}
 */
SI32_ATTR_CONST si32_bool_t si32_pwm_deadtime_guard_ok_f(const si32_t duty_high, const si32_t duty_low,
                                                         const si32_t period, const si32_t deadtime);

/**
 * @brief Compute the complementary (low-side) duty with dead-time subtraction.
 *
 * For a complementary half-bridge: low_duty = period - duty_high - 2 * deadtime.
 * Clamps to 0 if the result would be negative (shoot-through
 * condition).
 *
 * @param[in]  duty_high  High-side compare tick count (must be in [0, period]).
 * @param[in]  period     Timer auto-reload register value (must be > 0).
 * @param[in]  deadtime   Dead-time blank in ticks (must be >= 0).
 * @param[out] result     Pointer to store the complementary duty count.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_004}
 */
si32_error_t si32_pwm_complementary_low_f(const si32_t duty_high, const si32_t period, const si32_t deadtime,
                                          si32_t* const result);

/**
 * @brief Map an angle to a servo PWM pulse width in microseconds.
 *
 * Linear mapping: pulse_us = min_us + (angle_q16 * (max_us - min_us)) / full_scale_q16.
 * Typical servo parameters: min_us=1000, max_us=2000, full_scale_q16=65536.
 *
 * @param[in]  angle_q16       Angle in Q16 fixed-point (0..@p full_scale_q16).
 * @param[in]  min_us          Pulse width at zero position in mus (must be > 0).
 * @param[in]  max_us          Pulse width at full position in mus (must be > min_us).
 * @param[in]  full_scale_q16  Q16 value corresponding to maximum angle (must be > 0).
 * @param[out] result          Pointer to store the pulse width in mus.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre full_scale_q16 != 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_005}
 */
si32_error_t si32_pwm_servo_pulse_us_f(const si32_t angle_q16, const si32_t min_us, const si32_t max_us,
                                       const si32_t full_scale_q16, si32_t* const result);

/**
 * @brief Compute optimal timer prescaler and auto-reload register for a PWM frequency.
 *
 * Searches for a (prescaler, ARR) pair such that:
 *   f_pwm ~= @p clock_hz / ((prescaler + 1) * (ARR + 1))
 *
 * Constraints: ARR in [1, @p max_arr], prescaler in [0, @p max_prescaler].
 * The pair minimizing the frequency error is returned.
 *
 * @param[in]  clock_hz       Timer input clock in Hz (must be > 0).
 * @param[in]  desired_hz     Desired PWM frequency in Hz (must be > 0).
 * @param[in]  max_arr        Maximum allowed ARR value (e.g. 65535 for 16-bit, must be > 0).
 * @param[in]  max_prescaler  Maximum allowed prescaler value (e.g. 65535, must be >= 0).
 * @param[out] prescaler      Pointer to store the selected prescaler value.
 * @param[out] arr            Pointer to store the selected ARR value.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre desired_hz > 0 AND clock_hz > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_006}
 */
si32_error_t si32_pwm_prescaler_f(const si32_t clock_hz, const si32_t desired_hz, const si32_t max_arr,
                                  const si32_t max_prescaler, si32_t* const prescaler, si32_t* const arr);

/**
 * @brief Determine the 6-step BLDC commutation sector from the electrical angle.
 *
 * Maps a normalized electrical angle to one of six 60 deg-wide sectors (0-5)
 * used in 6-step (trapezoidal) BLDC commutation.
 * Sector 0 corresponds to angle in [0, period/6), sector 1 to [period/6, period/3), etc.
 *
 * @param[in] electrical_angle Electrical angle in [0, @p period) (will be normalized).
 * @param[in] period           Full electrical cycle period (must be > 0).
 * @return Sector index 0..5, or 0 if period is invalid.
 * @req{PWM_015}
 */
SI32_ATTR_CONST si32_t si32_pwm_bldc_sector_f(const si32_t electrical_angle, const si32_t period);

/**
 * @brief Clamp a duty-cycle count to a valid range with range validity check.
 *
 * Ensures min_duty <= result <= min(@p max_duty, @p period) and that the
 * parameters are self-consistent (min_duty >= 0, max_duty <= period).
 *
 * @param[in]  duty      Raw duty tick count to clamp.
 * @param[in]  period    Timer auto-reload register value (must be > 0).
 * @param[in]  min_duty  Minimum allowed duty (must be >= 0).
 * @param[in]  max_duty  Maximum allowed duty (must be <= period).
 * @param[out] result    Pointer to store the clamped duty count.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_007}
 */
si32_error_t si32_pwm_duty_clamp_f(const si32_t duty, const si32_t period, const si32_t min_duty, const si32_t max_duty,
                                   si32_t* const result);

/**
 * @brief Apply a phase offset to a duty value for three-phase interleaved PWM.
 *
 * Computes (duty + phase_shift) modulo period so that the result stays
 * within [0, period).  Used to generate phase-shifted PWM carriers for
 * three-phase inverters or interleaved DC-DC converters.
 *
 * @param[in]  duty         Current duty tick count.
 * @param[in]  period       Timer auto-reload register value (must be > 0).
 * @param[in]  phase_shift  Phase offset in ticks.
 * @param[out] result       Pointer to store the phase-shifted duty in [0, period).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre period > 0 (checked at runtime — violation returns SI32_ERROR_DOMAIN).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (period <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_008}
 */
si32_error_t si32_pwm_phase_shift_f(const si32_t duty, const si32_t period, const si32_t phase_shift,
                                    si32_t* const result);

/**
 * @brief Compute the actual PWM frequency from timer register values.
 *
 * Calculates f_pwm = clock_hz / (prescaler * arr), which is
 * the frequency loaded into the hardware timer.  Useful for verifying
 * that programmed register values produce the desired frequency.
 *
 * @param[in]  clock_hz   Timer input clock in Hz (must be > 0).
 * @param[in]  prescaler  Timer prescaler register value (must be > 0).
 * @param[in]  arr        Timer auto-reload register value (must be > 0).
 * @param[out] result     Pointer to store the resulting frequency in Hz.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre prescaler > 0 AND arr > 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_009}
 */
si32_error_t si32_pwm_frequency_hz_f(const si32_t clock_hz, const si32_t prescaler, const si32_t arr,
                                     si32_t* const result);

/**
 * @brief Express a duty count as an integer percentage in hundredths (0-10000).
 *
 * Computes @p duty * 10000 / @p period so that, for example, a 50 %
 * duty cycle is represented as 5000 and 100 % as 10000.
 *
 * @param[in]  duty    Compare register value (must be in [0, period]).
 * @param[in]  period  Auto-reload register value (must be > 0).
 * @param[out] result  Pointer to store the duty in hundredths of a percent.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @pre period > 0 (checked at runtime — violation returns SI32_ERROR_DIVIDE_BY_ZERO).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_010}
 */
si32_error_t si32_pwm_duty_percent_x100_f(const si32_t duty, const si32_t period, si32_t* const result);

/**
 * @brief Advance a duty cycle one step toward a target for soft-start ramps.
 *
 * Increases @p current_duty by @p step toward @p target_duty, clamped
 * at @p target_duty.  Useful for motor soft-start sequences where the duty
 * must not jump to its operating point instantaneously.
 *
 * @param[in]  current_duty  Current duty tick count.
 * @param[in]  target_duty   Target duty tick count (must be >= current_duty for ramp-up).
 * @param[in]  step          Amount to advance per call (must be > 0).
 * @param[out] result        Pointer to store the new duty tick count.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_011}
 */
si32_error_t si32_pwm_soft_start_step_f(const si32_t current_duty, const si32_t target_duty, const si32_t step,
                                        si32_t* const result);

/**
 * @brief Decode a 3-bit Hall sensor pattern to a BLDC commutation sector (1-6).
 *
 * Maps the 6 valid Hall states (hall_a, hall_b, hall_c in {0,1}) to a sector
 * index 1-6 per the standard 120 deg-displaced Hall sensor truth table.
 * Each Hall input SHALL be constrained to {0, 1}; any value outside this set
 * returns SI32_ERROR_INVALID_ARGUMENT.  Combined patterns 000 and 111 are
 * also invalid (fault conditions).
 *
 * @param[in]  hall_a   Hall sensor A output (constrained to 0 or 1).
 * @param[in]  hall_b   Hall sensor B output (constrained to 0 or 1).
 * @param[in]  hall_c   Hall sensor C output (constrained to 0 or 1).
 * @param[out] result   Pointer to store the commutation sector (1-6).
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{PWM_012}
 */
si32_error_t si32_pwm_bldc_hall_sector_f(const si32_t hall_a, const si32_t hall_b, const si32_t hall_c,
                                         si32_t* const result);

/** @} */

#endif /* SI32_PWM_H */
