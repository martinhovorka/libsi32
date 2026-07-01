// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_fixed.h
 * @brief Fixed-point arithmetic: Q16 and Q31 trigonometry, exponentials, and utility functions.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Fixed-point mathematical functions in Q16 and Q31 representations
 * for systems without hardware floating-point.  This header provides
 * operations to:
 *
 *  - convert between Q8, Q16, Q24, and Q31 representations;
 *  - perform generic Q-format fractional-bit shifting;
 *  - compute sine, cosine, tangent, arcsine, arccosine, and atan2;
 *  - compute exponentials (2^x, e^x), logarithms (ln, log2, log10),
 *    square root, reciprocal, and reciprocal square root;
 *  - compute hyperbolic functions (sinh, cosh, tanh);
 *  - perform general power (base^exp) via exp-log;
 *  - perform Q15 saturating multiply and multiply-accumulate;
 *  - normalize values to Q15 range with exponent;
 *  - step a discrete PID controller in Q16;
 *  - compute slopes, linear interpolation, smoothstep, and bilinear
 *    interpolation;
 *  - apply hysteretic comparators and symmetric magnitude clamping;
 *  - wrap Q16 values to a half-open signed range.
 *
 * All transcendental functions use polynomial or CORDIC approximations
 * with bounded error documented per function.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_FIXED_H
#define SI32_FIXED_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup fixed Extended Fixed-Point Arithmetic
 *  @brief Q-format conversions, CORDIC-based trigonometry, fixed-point
 *         exponentials and logarithms, Q15 DSP helpers, and composite
 *         fixed-point controllers.
 *
 *  Q16 means 16 fractional bits: 1.0 = 65536.
 *  Q15 means 15 fractional bits: 1.0 = 32768.
 *  Q24 means 24 fractional bits: 1.0 = 16777216.
 *  Q8  means  8 fractional bits: 1.0 = 256.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  @par Numerical Stability
 *  All Q16 operations truncate toward zero. Intermediate widening to
 *  si32_i64_t prevents overflow but final results lose the lower 16 bits.
 *  Repeated multiply-then-shift chains accumulate truncation error.

 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_math.h
 *  @see si32_arithmetic_checked.h
 *  @see si32_angle.h  Integer angle arithmetic: normalization, shortest-distance, and interpolation.
 *  @see si32_calibrate.h  Sensor calibration and signal conditioning primitives.
 *  @see si32_control.h  Control-system primitives: PID, rate limiters, hysteresis, and dead-zone.
 *  @see si32_convert.h  Safe integer type conversions with range checking.
 *  @see si32_decimal.h  Base-10 scaled integer decimal arithmetic.
 *  @see si32_numerics.h  Numerical methods: polynomial evaluation, root finding, integration.
 *  @see si32_physics.h  Integer physics: kinematics, projectile motion, collision, and gravity.
 *  @see si32_secd.h  Secondary-value protection: dual-store compare, inverse coding, and heartbeat.
 *  @see si32_signal.h  Integer signal processing: FIR, IIR, CORDIC, DFT, and decimation.
 *
 *  @par Numerical Properties
 *  - Format: Q15.16 signed fixed-point (16 integer bits + 16 fractional bits).
 *  - Range: [-32768.0, +32767.99998] with resolution 1/65536 (approx 1.5e-5).
 *  - Rounding: Truncation toward negative infinity on multiply/divide.
 *  - Precision: Maximum error is 1 ULP (1/65536) per operation.
 *  - Overflow: Checked via si32_i64_t widening; returns SI32_ERROR_OVERFLOW.
 *  - Monotonicity: All monotone mathematical functions preserve monotonicity.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                        | Effect                          | Detection                                 | Mitigation                           |
 *  |-------------------------------------|---------------------------------|-------------------------------------------|--------------------------------------|
 *  | Precision loss on Q-format multiply | Accumulated rounding error      | 64-bit intermediate before shift          | Round-to-nearest before truncation   |
 *  | CORDIC iteration count wrong        | Trigonometric result inaccurate | Fixed iteration count (16 or 32)          | Compile-time constant for iterations |
 *  | NULL pointer passed                 | No result written               | NULL check at entry                       | Return SI32_ERROR_NULL_POINTER       |
 *  | Overflow in Q16 multiply            | Product exceeds 32-bit range    | 64-bit intermediate with saturation check | Return SI32_ERROR_OVERFLOW           |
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
 *  - Types: CHAR_BIT == 8; si32_i64_t is 64-bit signed; type widths match stdint.h definitions.
 *  - Build flags: -std=c99 -pedantic -Wall -Wextra -Werror.
 *
 *  @{
 */
/* clang-format on */

/* --- Q-Format Conversion -------------------------------------------------- */

/**
 * @brief Convert a Q16 value to Q8 with rounding and overflow detection.
 *
 * Right-shifts by 8 with round-half-up: (a + 128) >> 8.
 *
 * @param[in]  a      Q16 input value.
 * @param[out] result Pointer to store the Q8 result (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the Q8 representation (a >> 8, rounded).
 * @post On any error return, *result is unchanged.
 * @req{FIX_001}
 */
si32_error_t si32_fix_q16_to_q8_f(const si32_t a, si32_t* const result);

/**
 * @brief Convert a Q8 value to Q16 (always succeeds for valid Q8 input).
 *
 * Left-shifts by 8 via unsigned cast: (u32)a << 8.
 *
 * @param[in] a Q8 input value.
 * @return Q16 representation of the Q8 input (a << 8); for inputs in [-8388608, 8388607], result is in [-2147483648, 2147418112].
 * @req{FIX_002}
 */
SI32_ATTR_CONST si32_t si32_fix_q8_to_q16_f(const si32_t a);

/**
 * @brief Convert a Q16 value to Q24 with overflow detection.
 *
 * Left-shifts by 8 (multiplies by 256) via 64-bit intermediate
 * and returns SI32_ERROR_OVERFLOW if the result exceeds 32 bits.
 *
 * @param[in]  a      Q16 input value.
 * @param[out] result Pointer to store the Q24 result (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains the Q24 representation of the input.
 * @post On any error return, *result is unchanged.
 * @req{FIX_030}
 */
si32_error_t si32_fix_q16_to_q24_f(const si32_t a, si32_t* const result);

/**
 * @brief Convert a Q24 value to Q16 with rounding (right-shift by 8).
 *
 * Adds 128 (0.5 in Q24) and right-shifts by 8 for round-half-up.
 *
 * @param[in] a Q24 input value.
 * @return Q16 representation of the Q24 input (a >> 8, rounded); result is in [-8388608, 8388607] for any Q24 si32_t input.
 * @req{FIX_020}
 */
SI32_ATTR_CONST si32_t si32_fix_q24_to_q16_f(const si32_t a);

/**
 * @brief Generic Q-format shift: convert value from q_in fractional bits to q_out.
 *
 * Shifts left (q_out > q_in) or right (q_out < q_in) with overflow
 * detection on upward shifts and rounding on downward shifts.
 *
 * @param[in]  a      Input value (q_in fractional bits).
 * @param[in]  q_in   Number of fractional bits in the input (if outside [0, 30], SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[in]  q_out  Number of fractional bits in the output (if outside [0, 30], SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] result Pointer to store the converted value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the converted value.
 * @post On any error return, *result is unchanged.
 * @req{FIX_003}
 */
si32_error_t si32_fix_qconv_f(const si32_t a, const si32_t q_in, const si32_t q_out, si32_t* const result);

/* --- Trigonometry (Q16) --------------------------------------------------- */

/**
 * @brief Compute sine and cosine simultaneously for angle in Q16 (2^16 = 2pi).
 *        More efficient than two separate lookups.
 *
 * Uses a CORDIC-based algorithm in the first quadrant, then applies
 * sign flips to produce sine and cosine for the full circle.
 *
 * @param[in]  angle_q16 Angle in Q16 units (full circle = 65536).
 * @param[out] sin_q16   Pointer to store sine in Q16 [-65536, 65536] (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] cos_q16   Pointer to store cosine in Q16 [-65536, 65536] (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note More efficient than two separate sin/cos calls.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *sin_q16 and *cos_q16 contain the sine and cosine values.
 * @post On any error return, *sin_q16 and *cos_q16 are unchanged.
 * @req{FIX_004}
 */
si32_error_t si32_fix_sincos_q16_f(const si32_t angle_q16, si32_t* const sin_q16, si32_t* const cos_q16);

/**
 * @brief Full-quadrant atan2 in Q16 radians (2^16 ~= 2pi).
 *
 * Reduces the angle to the first quadrant and applies CORDIC iterations,
 * then reconstructs the full-circle angle in [0, 65535].
 *
 * @param[in]  y      Y component.
 * @param[in]  x      X component.
 * @param[out] result Pointer to store the angle in Q16 range [0, 65535]
 *                    (maps [0, 2pi); if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned;
 *                    if x==0 && y==0, SI32_ERROR_DOMAIN is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (x==0 && y==0).
 * @post On success, *result contains the full-quadrant angle in Q16 range [0, 65535].
 * @post On any error return, *result is unchanged.
 * @req{FIX_005}
 */
si32_error_t si32_fix_atan2_full_q16_f(const si32_t y, const si32_t x, si32_t* const result);

/**
 * @brief Convert integer degrees to Q16 radians.
 *        Result = degrees * 65536 / 360 (truncated).
 *
 * Performs a unit conversion from integer degrees to Q16 radians using
 * integer multiply and divide: result = degrees * 65536 / 360.
 *
 * @param[in] degrees Angle in whole degrees.
 * @return Angle in Q16 radians (degrees * 65536 / 360; result in [0, 65535] for degrees in [0, 359]).
 * @req{FIX_031}
 */
SI32_ATTR_CONST si32_t si32_fix_deg_to_q16rad_f(const si32_t degrees);

/**
 * @brief Convert Q16 radians to integer degrees (rounded).
 *        Result = rad_q16 * 360 / 65536 (rounded).
 *
 * Performs a unit conversion from Q16 radians to integer degrees using
 * integer multiply and divide with rounding bias: (rad_q16 * 360 + 32768) / 65536.
 *
 * @param[in] rad_q16 Angle in Q16 radians.
 * @return Angle rounded to nearest whole degree ((rad_q16 * 360 + 32768) / 65536; result in [0, 359] for rad_q16 in [0, 65535]).
 * @req{FIX_021}
 */
SI32_ATTR_CONST si32_t si32_fix_q16rad_to_deg_f(const si32_t rad_q16);

/* --- Exponentials and Logarithms (Q16) ------------------------------------ */

/**
 * @brief 2^x approximation in Q16: input x is in Q16 (range approximately [-1, 14]).
 *
 * Separates x into integer and fractional parts, evaluates a polynomial
 * approximation on the fractional part, then applies the integer shift.
 *
 * @param[in]  x_q16  Exponent in Q16.
 * @param[out] result Pointer to store 2^x in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @warning Overflow at integer part >= 15; underflow to 0 at integer part < -16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW.
 * @post On success, *result contains 2^x in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_006}
 */
si32_error_t si32_fix_exp2_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Natural logarithm approximation in Q16: ln(x) for x > 0 in Q16.
 *
 * Uses range reduction (find leading bit, normalize to [0.5, 1)) then
 * evaluates a polynomial approximation on the normalized argument.
 *
 * @param[in]  x_q16  Input value in Q16 (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[out] result Pointer to store ln(x) in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains ln(x) in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_007}
 */
si32_error_t si32_fix_ln_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Base-2 logarithm with fractional bits preserved, in Q16.
 *
 * Computes ln(x) / ln(2) using the natural logarithm result.
 *
 * @param[in]  x_q16  Input value in Q16 (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[out] result Pointer to store log2(x) in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @warning Division by ln(2) can produce truncated results for large inputs.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains log2(x) in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_008}
 */
si32_error_t si32_fix_log2_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Exponential (e^x) approximation in Q16.
 *
 * Converts x to log_2 units (x / ln(2)) and delegates to exp2_q16.
 *
 * @param[in]  x_q16  Exponent in Q16 (valid range approximately [-10, 10] in Q16).
 * @param[out] result Pointer to store e^x in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @warning Conversion x * 65536 / ln(2) can overflow before exp2 checks.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains e^x in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_009}
 */
si32_error_t si32_fix_exp_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Integer square root of a Q16 value, result in Q16.
 *        Equivalent to computing sqrt of the real value represented by x_q16.
 *
 * Computes the integer square root of a Q16 fixed-point value using iterative
 * bit-by-bit extraction. The result is in Q16 format representing sqrt(x).
 *
 * @param[in]  x_q16  Non-negative input in Q16 (if < 0, SI32_ERROR_DOMAIN is returned).
 * @param[out] result Pointer to store sqrt(x) in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains sqrt(x) in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_010}
 */
si32_error_t si32_fix_sqrt_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Reciprocal approximation in Q16: 1/x for x != 0.
 *
 * Computes 65536^2 / x_q16 using 64-bit intermediate.
 *
 * @param[in]  x_q16  Input value in Q16 (if == 0, SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store 1/x in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @warning Small inputs near +/-1 in Q16 will overflow.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO (x_q16 == 0),
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains 1/x in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_011}
 */
si32_error_t si32_fix_recip_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Reciprocal square root approximation in Q16: 1/sqrt(x) for x > 0.
 *
 * Chains sqrt_q16 and recip_q16: computes sqrt(x), then 1/sqrt(x).
 *
 * @param[in]  x_q16  Positive input in Q16 (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[out] result Pointer to store 1/sqrt(x) in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @warning Reciprocal of small sqrt values overflows.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OVERFLOW,
 *         SI32_ERROR_DIVIDE_BY_ZERO, SI32_ERROR_DOMAIN.
 * @post On success, *result contains 1/sqrt(x) in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_012}
 */
si32_error_t si32_fix_rsqrt_q16_f(const si32_t x_q16, si32_t* const result);

/* --- Q15 DSP (Normalized -1 to +1) --------------------------------------- */

/**
 * @brief Q15 saturating multiply: (a * b) >> 15 with saturation at +/-32767.
 *        Special-cases the 0x8000 * 0x8000 product per ARM DSP convention.
 *
 * Multiplies two Q15 values using a 32-bit intermediate and shifts the
 * product right by 15 bits. Saturates the result to the Q15 range
 * [-32768, 32767] on overflow.
 *
 * @param[in] a First Q15 factor.
 * @param[in] b Second Q15 factor.
 * @return Q15 saturating product ((a * b) >> 15, saturated; result in [-32768, 32767]).
 * @req{FIX_022}
 */
SI32_ATTR_CONST si32_t si32_fix_mul_q15_f(const si32_t a, const si32_t b);

/**
 * @brief Q15 saturating multiply-accumulate: acc + (a * b) >> 15.
 *
 * Accumulates the Q15 product into the running sum, saturating the final
 * result to avoid overflow. Uses a wider intermediate for the multiply step.
 *
 * @param[in] acc Accumulator (Q15 or wider).
 * @param[in] a   First Q15 factor.
 * @param[in] b   Second Q15 factor.
 * @return Updated Q15 accumulator (acc + ((a * b) >> 15)); result in the si32_t range.
 * @req{FIX_032}
 */
SI32_ATTR_CONST si32_t si32_fix_mac_q15_f(const si32_t acc, const si32_t a, const si32_t b);

/**
 * @brief Normalize a value to Q15 range, returning the base-2 exponent.
 *        Finds shift such that |normalized| is in [16384, 32767] (or 0 for input == 0).
 *
 * Iteratively shifts the value left or right until its magnitude is in
 * [16384, 32767]. Returns the binary exponent (number of shifts applied).
 * Input 0 maps to normalized=0, exponent=0.
 *
 * @param[in]  value      Input value.
 * @param[out] normalized Pointer to store the Q15-normalized value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out] exponent   Pointer to store the binary exponent (shift applied; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *normalized and *exponent contain the normalized value and binary exponent.
 * @post On any error return, *normalized and *exponent are unchanged.
 * @note Complexity: O(n) where n is the number of leading zeros in |value|; worst case 31 iterations.
 * @req{FIX_013}
 */
si32_error_t si32_fix_normalize_q15_f(const si32_t value, si32_t* const normalized, si32_t* const exponent);

/* --- Composite Fixed-Point Controllers ------------------------------------ */

/**
 * @brief Discrete PID controller step in Q16.
 *        output = Kp*e + Ki*integral + Kd*(e - prev_error).
 *        Updates the integral and previous-error state in place.
 *
 * Computes error = setpoint - measured, then accumulates the integral
 * (saturated to INT32 bounds) and derivative (error - prev_error).
 * All three PID terms use 64-bit intermediate products.
 *
 * @param[in]     setpoint   Desired set point (Q16).
 * @param[in]     measured   Measured process value (Q16).
 * @param[in]     kp_q16     Proportional gain (Q16).
 * @param[in]     ki_q16     Integral gain (Q16).
 * @param[in]     kd_q16     Derivative gain (Q16).
 * @param[in,out] integral   Pointer to the running integral accumulator (Q16; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[in,out] prev_error Pointer to the previous error (Q16, updated in place; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @param[out]    output     Pointer to store the controller output (Q16; if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @warning Integral accumulator saturates to [INT32_MIN, INT32_MAX].
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *output contains the PID output and *integral and *prev_error are updated.
 * @post On any error return, *output, *integral, and *prev_error are unchanged.
 * @req{FIX_014}
 */
si32_error_t si32_fix_pid_step_q16_f(const si32_t setpoint, const si32_t measured, const si32_t kp_q16,
                                     const si32_t ki_q16, const si32_t kd_q16, si32_t* const integral,
                                     si32_t* const prev_error, si32_t* const output);

/**
 * @brief Compute the slope dy/dx as a Q16 fixed-point value.
 *
 * Computes (dy << 16) / dx using a 64-bit intermediate.
 *
 * @param[in]  dy     Numerator (change in Y).
 * @param[in]  dx     Denominator (change in X; if == 0, SI32_ERROR_DIVIDE_BY_ZERO is returned).
 * @param[out] result Pointer to store (dy << 16) / dx (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @warning Numerator (dy << 16) can overflow before division.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains (dy << 16) / dx.
 * @post On any error return, *result is unchanged.
 * @req{FIX_015}
 */
si32_error_t si32_fix_slope_q16_f(const si32_t dy, const si32_t dx, si32_t* const result);

/**
 * @brief Hysteretic comparator in Q16: update binary state based on two thresholds.
 *
 * Implements a two-threshold hysteresis comparator. When the current state is
 * low (0), transitions high (1) when value >= hi_q16. When the current state
 * is high (1), transitions low (0) when value <= lo_q16.
 *
 * @param[in] state  Current comparator state (0 or 1).
 * @param[in] value  Current input value (Q16).
 * @param[in] lo_q16 Lower threshold in Q16; state -> 0 when value <= lo_q16.
 * @param[in] hi_q16 Upper threshold in Q16; state -> 1 when value rises above.
 * @return New comparator state (0 or 1).
 * @req{FIX_033}
 */
SI32_ATTR_CONST si32_t si32_fix_hysteresis_q16_f(const si32_t state, const si32_t value, const si32_t lo_q16,
                                                 const si32_t hi_q16);

/**
 * @brief Tangent in Q16 via sin/cos.
 *
 * Computes sin/cos and divides.
 * @param[in]  angle_q16 Angle in Q16 radians.
 * @param[out] result    Pointer to store the tangent in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note When the CORDIC cosine result is exactly zero (angle at +-pi/2), the function returns SI32_ERROR_DOMAIN without computing a result.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (cos(angle) == 0).
 * @post On success, *result contains the tangent value in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_016}
 */
si32_error_t si32_fix_tan_q16_f(const si32_t angle_q16, si32_t* const result);

/**
 * @brief Arcsine in Q16 (CORDIC or polynomial approximation).
 *
 * Computes asin(x) via atan2(x, sqrt(1 - x^2)). Input must be in
 * [-65536, 65536] (i.e. [-1, 1] in Q16).
 *
 * @param[in]  x_q16  Input in Q16 (if outside [-65536, 65536], SI32_ERROR_DOMAIN is returned).
 * @param[out] result Pointer to store the arcsine in Q16 radians (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains the arcsine in Q16 radians.
 * @post On any error return, *result is unchanged.
 * @req{FIX_017}
 */
si32_error_t si32_fix_asin_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Arccosine in Q16.
 *
 * Computes acos(x) via atan2(sqrt(1 - x^2), x). Input must be in
 * [-65536, 65536] (i.e. [-1, 1] in Q16).
 *
 * @param[in]  x_q16  Input in Q16 (if outside [-65536, 65536], SI32_ERROR_DOMAIN is returned).
 * @param[out] result Pointer to store the arccosine in Q16 radians (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @note Result wraps to [0, pi] in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains the arccosine in Q16 radians.
 * @post On any error return, *result is unchanged.
 * @req{FIX_018}
 */
si32_error_t si32_fix_acos_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief General power base^exp in Q16 via exp(exp * ln(base)).
 *
 * Computes an arbitrary real-valued power in Q16.16 fixed-point by evaluating
 * exp(exponent * ln(base)). The base must be positive. Returns an error on
 * domain violations or if the result overflows the Q16 range.
 *
 * @param[in]  base_q16 Base in Q16 (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[in]  exp_q16  Exponent in Q16.
 * @param[out] result   Pointer to store the result in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains base^exp in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_019}
 */
si32_error_t si32_fix_pow_q16_f(const si32_t base_q16, const si32_t exp_q16, si32_t* const result);

/**
 * @brief Clamp a Q16 value to [lo, hi].
 *
 * Restricts the input value to the closed interval [lo, hi]. Returns lo if
 * value < lo, hi if value > hi, otherwise value unchanged.
 *
 * @param[in]  value  Q16 value to clamp.
 * @param[in]  lo     Lower bound in Q16.
 * @param[in]  hi     Upper bound in Q16 (if lo > hi, SI32_ERROR_INVALID_ARGUMENT is returned).
 * @param[out] result Pointer to store the clamped value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, *result contains the value clamped to [lo, hi].
 * @post On any error return, *result is unchanged.
 * @req{FIX_034}
 */
si32_error_t si32_fix_clamp_q16_f(const si32_t value, const si32_t lo, const si32_t hi, si32_t* const result);

/**
 * @brief Hyperbolic sine in Q16.
 *
 * Computes sinh(x) = (e^x - e^(-x)) / 2 by chaining two exp calls.
 *
 * @param[in]  x_q16  Input in Q16.
 * @param[out] result Pointer to store sinh(x) in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @warning Negation of x_q16 can overflow if x == INT32_MIN.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains sinh(x) in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_035}
 */
si32_error_t si32_fix_sinh_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Hyperbolic cosine in Q16.
 *
 * Computes cosh(x) = (e^x + e^(-x)) / 2 by chaining two exp calls.
 *
 * @param[in]  x_q16  Input in Q16.
 * @param[out] result Pointer to store cosh(x) in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @warning Same negation and overflow risks as sinh.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, *result contains cosh(x) in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_036}
 */
si32_error_t si32_fix_cosh_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Hyperbolic tangent in Q16.
 *
 * Computes tanh(x) = sinh(x) / cosh(x); uses a nonzero guard on
 * the cosh denominator to avoid division by zero.
 *
 * @param[in]  x_q16  Input in Q16.
 * @param[out] result Pointer to store tanh(x) in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 *
 * @note Division by zero is prevented internally via a nonzero guard on
 *       the cosh denominator.
 * @post On success, *result contains tanh(x) in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_023}
 */
si32_error_t si32_fix_tanh_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Base-10 logarithm in Q16.
 *
 * Computes ln(x) / ln(10) using the natural logarithm result.
 *
 * @param[in]  x_q16  Input in Q16 (if <= 0, SI32_ERROR_DOMAIN is returned).
 * @param[out] result Pointer to store log10(x) in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN.
 * @post On success, *result contains log10(x) in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_024}
 */
si32_error_t si32_fix_log10_q16_f(const si32_t x_q16, si32_t* const result);

/**
 * @brief Linear interpolation of two Q16 values.
 *
 * Computes @p a_q16 + (@p b_q16 - @p a_q16) * @p t_q16 / 65536 using
 * 64-bit intermediate arithmetic.  When @p t_q16 == 0 the result is
 * @p a_q16; when @p t_q16 == 65536 the result is @p b_q16.
 * @p t_q16 is clamped to [0, 65536] before use.
 *
 * @param[in]  a_q16   Start value in Q16.
 * @param[in]  b_q16   End value in Q16.
 * @param[in]  t_q16   Interpolation factor in Q16 (0 = a, 65536 = b).
 * @param[out] result  Pointer to store the interpolated Q16 value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the linearly interpolated Q16 value.
 * @post On any error return, *result is unchanged.
 * @req{FIX_025}
 */
si32_error_t si32_fix_lerp_q16_f(const si32_t a_q16, const si32_t b_q16, const si32_t t_q16, si32_t* const result);

/**
 * @brief Cubic smoothstep in Q16: 3t^2 - 2t^3.
 *
 * Evaluates the smoothstep polynomial at parameter @p t_q16 in [0, 65536].
 * The output is monotonically increasing from 0 to 65536 with zero first
 * derivative at both endpoints, providing C^1-continuous transitions.
 * @p t_q16 is clamped to [0, 65536] before evaluation.
 *
 * @param[in]  t_q16   Input in Q16 in [0, 65536].
 * @param[out] result  Pointer to store the smoothstep value in Q16 (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the cubic smoothstep value in Q16.
 * @post On any error return, *result is unchanged.
 * @req{FIX_026}
 */
si32_error_t si32_fix_smooth_step_q16_f(const si32_t t_q16, si32_t* const result);

/**
 * @brief Clamp a Q16 value to a symmetric magnitude bound.
 *
 * Returns max(-@p mag_q16, min(@p mag_q16, @p x_q16)).  Equivalent to
 * si32_fix_clamp_q16_f(x, -mag, +mag) but expressed as a single magnitude
 * argument, which is safer for symmetric actuator and error-signal clamping.
 *
 * @param[in]  x_q16    Value to clamp in Q16.
 * @param[in]  mag_q16  Non-negative magnitude bound in Q16 (if < 0, SI32_ERROR_DOMAIN is returned).
 * @param[out] result   Pointer to store the clamped value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN
 *         (mag_q16 < 0).
 * @post On success, *result contains x_q16 clamped to [-mag_q16, +mag_q16].
 * @post On any error return, *result is unchanged.
 * @req{FIX_027}
 */
si32_error_t si32_fix_clamp_mag_q16_f(const si32_t x_q16, const si32_t mag_q16, si32_t* const result);

/**
 * @brief Bilinear interpolation of four corner Q16 values on a unit square.
 *
 * Computes:
 *   result = v00 * (1-sx) * (1-sy)
 *           + v10 * sx * (1-sy)
 *           + v01 * (1-sx) * sy
 *           + v11 * sx * sy
 * where sx = @p tx_q16 / 65536 and sy = @p ty_q16 / 65536, clamped to [0, 1].
 *
 * @param[in]  v00     Corner value at (0,0) in Q16.
 * @param[in]  v10     Corner value at (1,0) in Q16.
 * @param[in]  v01     Corner value at (0,1) in Q16.
 * @param[in]  v11     Corner value at (1,1) in Q16.
 * @param[in]  tx_q16  X interpolation factor in Q16 (clamped to [0, 65536]).
 * @param[in]  ty_q16  Y interpolation factor in Q16 (clamped to [0, 65536]).
 * @param[out] result  Pointer to store the interpolated Q16 value (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains the bilinearly interpolated Q16 value.
 * @post On any error return, *result is unchanged.
 * @req{FIX_028}
 */
si32_error_t si32_fix_bilinear_q16_f(const si32_t v00, const si32_t v10, const si32_t v01, const si32_t v11,
                                     const si32_t tx_q16, const si32_t ty_q16, si32_t* const result);

/**
 * @brief Wrap a Q16 value to the half-open range [-65536, +65536).
 *
 * Equivalent to wrapping to the symmetric unit circle [-1.0, +1.0) in Q16.
 * Useful for wrapping phase accumulators and normalised fractional values
 * without a divide.
 *
 * @param[in]  x_q16  Input Q16 value.
 * @param[out] result Pointer to store the wrapped value in [-65536, +65536) (if SI32_NULL_PTR, SI32_ERROR_NULL_POINTER is returned).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, *result contains x_q16 wrapped to [-65536, +65536).
 * @post On any error return, *result is unchanged.
 * @req{FIX_029}
 */
si32_error_t si32_fix_wrap_unit_q16_f(const si32_t x_q16, si32_t* const result);

/** @} */

#endif /* SI32_FIXED_H */
