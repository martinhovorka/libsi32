// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_numerics.h
 * @brief Numerical methods: polynomial evaluation, root finding, integration.
 * @version 1.0.0
 * @date 2026-05-20
 *
 * Single-step numerical methods for function approximation, root
 * finding, and quadrature in integer or Q16 arithmetic.  This header
 * provides operations to:
 *
 *  - evaluate polynomials via Horner's method;
 *  - perform one Newton-Raphson root-finding iteration;
 *  - step a bisection root-finder (narrowing an interval);
 *  - accumulate trapezoidal and Simpson's rule quadrature;
 *  - perform Romberg extrapolation (Richardson acceleration) steps;
 *  - compute divided differences for interpolation tables;
 *  - evaluate Lagrange basis weights;
 *  - linearly interpolate between tabulated points;
 *  - step a fixed-point iteration toward convergence.
 *
 * Each function performs exactly one iteration or accumulation step;
 * the caller manages convergence detection and step counts.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_NUMERICS_H
#define SI32_NUMERICS_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup numerics Numerical Methods and Approximation
 *  @brief Polynomial evaluation, interpolation, and iterative numeric kernels.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  @par Numerical Stability
 *  All Q16 operations truncate toward zero. Intermediate widening to
 *  si32_i64_t prevents overflow but final results lose the lower 16 bits.
 *  Repeated multiply-then-shift chains accumulate truncation error.

 *  Array-parameter functions (polynomial evaluation, interpolation, Chebyshev
 *  series) are O(n) in the number of coefficients or table entries.  Single-
 *  value step functions are O(1).  Each function is annotated with @note
 *  Complexity where applicable.
 *  @see si32_math.h
 *  @see si32_fixed.h
 *
 *  @par Numerical Properties
 *  - Integer square root: Floor of exact result (always <= true value).
 *  - Integer log2: Floor of exact result.
 *  - Power: Exact for representable results; overflow-checked.
 *  - GCD: Exact via Euclidean algorithm.
 *  - Commutativity: GCD, LCM, min, max are commutative.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                     | Effect                                    | Detection                      | Mitigation                                    |
 *  |----------------------------------|-------------------------------------------|--------------------------------|-----------------------------------------------|
 *  | Polynomial evaluation overflow   | Intermediate Horner product exceeds range | 64-bit intermediate with check | Return SI32_ERROR_OVERFLOW                    |
 *  | Root finder fails to converge    | Stale approximation returned              | Iteration-count limit          | Return SI32_ERROR_DOMAIN after max iterations |
 *  | NULL pointer passed              | No result written                         | NULL check at entry            | Return SI32_ERROR_NULL_POINTER                |
 *  | Interpolation outside data range | Extrapolation with unbounded error        | Range check on input           | Return SI32_ERROR_OUT_OF_RANGE                |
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
 *  - Integer width: CHAR_BIT == 8; Q16 fixed-point uses 16-bit shift (>>16) on 8-bit bytes.
 *
 *  @{
 */
/* clang-format on */

/**
 * @brief Evaluate a polynomial using Horner's method.
 *
 * Evaluates the polynomial using an overflow-safe 64-bit accumulator.
 * Coefficients are ordered lowest degree first (constant at index 0).
 * Iterates backward: acc = acc * x + coeff[i].
 *
 * @param[in]  coefficients Array of coefficients (lowest degree first, constant at index 0).
 * @param[in]  count        Number of coefficients.
 * @param[in]  x            Evaluation point.
 * @param[out] result       Pointer to store the polynomial value.
 * @note Complexity: O(n) where n = count (Horner iterations).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_poly_eval_f(const si32_t* const coefficients, const si32_t count, const si32_t x,
                                  si32_t* const result);

/**
 * @brief Evaluate a polynomial in Q16 fixed-point using Horner's method.
 *
 * Evaluates using Horner's method with per-iteration Q16 normalisation:
 * acc = (acc * x_q16 / 65536) + coeff[i]. Coefficients are ordered lowest
 * degree first (constant at index 0).
 *
 * @param[in]  coefficients_q16 Array of Q16 coefficients (lowest degree first, constant at index 0).
 * @param[in]  count            Number of coefficients.
 * @param[in]  x_q16            Evaluation point in Q16 format.
 * @param[out] result_q16       Pointer to store the Q16 polynomial value.
 * @note Complexity: O(n) where n = count (Horner iterations in Q16).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_002}
 */
si32_error_t si32_num_poly_eval_q16_f(const si32_t* const coefficients_q16, const si32_t count, const si32_t x_q16,
                                      si32_t* const result_q16);

/**
 * @brief Piecewise-linear interpolation over a table of (x, y) pairs.
 *
 * Locates the segment containing x by linear scan, then interpolates
 * y = y[i-1] + (x - x[i-1]) * (y[i] - y[i-1]) / (x[i] - x[i-1])
 * via 64-bit intermediate. Clamps to the first or last value if x
 * is outside the table range.
 *
 * @param[in]  xs     Sorted array of x coordinates.
 * @param[in]  ys     Corresponding y values.
 * @param[in]  count  Number of table entries (at least 2).
 * @param[in]  x      Query x value (clamped to table range).
 * @param[out] result Pointer to store the interpolated y value.
 * @warning Duplicate x values in the table cause division by zero.
 * @note Complexity: O(n) where n = count (linear scan for segment).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_003}
 */
si32_error_t si32_num_piecewise_linear_f(const si32_t* const xs, const si32_t* const ys, const si32_t count,
                                         const si32_t x, si32_t* const result);

/**
 * @brief Linearly interpolate a uniformly-spaced table (Q16 index).
 *
 * Splits x_q16 into integer index and Q16 fraction, then blends
 * table[idx] and table[idx+1] via 64-bit multiply. Clamps to
 * the first or last entry if x_q16 is out of range.
 *
 * @param[in]  table  Array of table values.
 * @param[in]  count  Number of table entries.
 * @param[in]  x_q16  Fractional index in Q16 (0 = first entry).
 * @param[out] result Pointer to store the interpolated value.
 * @note x_q16 is a fractional table index: 0 maps to the first entry,
 *       65536 to the second, and so on. Values outside the table range
 *       are clamped to the boundary entries.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_004}
 */
si32_error_t si32_num_lookup_interp_q16_f(const si32_t* const table, const si32_t count, const si32_t x_q16,
                                          si32_t* const result);

/**
 * @brief Compute the midpoint of a bisection interval.
 *
 * Computes an overflow-safe midpoint using bit decomposition:
 * mid = (lower/2) + (upper/2) + ((lower%2 + upper%2) / 2). This avoids
 * signed overflow when lower and upper span a large range.
 *
 * @param[in]  lower    Lower bound.
 * @param[in]  upper    Upper bound.
 * @param[out] midpoint Pointer to store (lower + upper) / 2.
 * @note Safe for the full INT32_MIN..INT32_MAX range.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_bisect_step_f(const si32_t lower, const si32_t upper, si32_t* const midpoint);

/**
 * @brief Single Newton-Raphson iteration step (Q16 fixed-point).
 *
 * Performs one Newton-Raphson iteration in Q16:
 * x_next = x - f(x)/f'(x), all values in Q16 fixed-point.
 *
 * @param[in]  x_q16      Current estimate (Q16).
 * @param[in]  fx_q16     Function value at x (Q16).
 * @param[in]  dfx_q16    Derivative at x (Q16).
 * @param[out] result_q16 Pointer to store the next estimate: x - f(x)/f'(x).
 * @note Single iteration only; caller must implement a convergence loop.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_newton_step_q16_f(const si32_t x_q16, const si32_t fx_q16, const si32_t dfx_q16,
                                        si32_t* const result_q16);

/**
 * @brief Single secant method iteration step (Q16 fixed-point).
 *
 * Computes x_next = x1 - f1 * (x1 - x0) / (f1 - f0) in Q16 arithmetic.
 *
 * @param[in]  x0_q16     Previous estimate (Q16).
 * @param[in]  f0_q16     Function value at x0 (Q16).
 * @param[in]  x1_q16     Current estimate (Q16).
 * @param[in]  f1_q16     Function value at x1 (Q16).
 * @param[out] result_q16 Pointer to store the next estimate.
 * @note Single iteration; the secant method can diverge for
 *       poorly-conditioned functions.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_secant_step_q16_f(const si32_t x0_q16, const si32_t f0_q16, const si32_t x1_q16,
                                        const si32_t f1_q16, si32_t* const result_q16);

/**
 * @brief Forward finite difference approximation of derivative (Q16).
 *
 * Computes (f(x+h) - f(x)) * 65536 / h in Q16 arithmetic.
 *
 * @param[in]  f_x_q16    f(x) in Q16 format.
 * @param[in]  f_xh_q16   f(x+h) in Q16 format.
 * @param[in]  h_q16      Step size h in Q16 format.
 * @param[out] result_q16 Pointer to store (f(x+h) - f(x)) / h in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_finite_diff_forward_q16_f(const si32_t f_x_q16, const si32_t f_xh_q16, const si32_t h_q16,
                                                si32_t* const result_q16);

/**
 * @brief Compute the absolute error between expected and observed values.
 *
 * Returns |expected - observed| via 64-bit widening.
 *
 * @param[in]  expected Expected value.
 * @param[in]  observed Observed value.
 * @param[out] result   Pointer to store |expected - observed|.
 * @warning Returns SI32_ERROR_OVERFLOW if the absolute difference exceeds
 *          INT32_MAX.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_abs_error_f(const si32_t expected, const si32_t observed, si32_t* const result);

/**
 * @brief Compute the relative error in Q16 fixed-point.
 *
 * Computes |expected - observed| * 65536 / |expected| in Q16 format.
 *
 * @param[in]  expected   Expected value (must not be zero).
 * @param[in]  observed   Observed value.
 * @param[out] result_q16 Pointer to store |expected - observed| / |expected| in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_rel_error_q16_f(const si32_t expected, const si32_t observed, si32_t* const result_q16);

/**
 * @brief Evaluate the derivative of a polynomial at a point.
 *
 * Applies Horner's method to the formal derivative. Each coefficient is
 * multiplied by its degree: acc = acc * x + i * coeff[i]. For constant
 * polynomials (count < 2) the result is zero.
 *
 * @param[in]  coefficients Polynomial coefficients (lowest degree first, constant at index 0).
 * @param[in]  count        Number of coefficients.
 * @param[in]  x            Evaluation point.
 * @param[out] result       Pointer to store derivative value.
 * @note Returns 0 for constant polynomials (count < 2).
 * @note Complexity: O(n) where n = count (Horner on formal derivative).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_poly_derivative_eval_f(const si32_t* const coefficients, const si32_t count, const si32_t x,
                                             si32_t* const result);

/**
 * @brief Perform one clamped Newton step in Q16.
 *
 * Performs one Newton-Raphson iteration with output clamped to
 * [lo, hi]: x_next = clamp(x - f(x)/f'(x), lo, hi).
 *
 * @param[in]  x_q16       Current estimate in Q16.
 * @param[in]  fx_q16      Function value at x in Q16.
 * @param[in]  dfx_q16     Derivative value at x in Q16.
 * @param[in]  lo_q16      Lower clamp bound in Q16.
 * @param[in]  hi_q16      Upper clamp bound in Q16.
 * @param[out] result_q16  Pointer to store clamped next estimate.
 * @note Clamped Newton for bounded root-finding; output is clipped to
 *       [lo_q16, hi_q16] after the Newton step.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_newton_clamped_step_q16_f(const si32_t x_q16, const si32_t fx_q16, const si32_t dfx_q16,
                                                const si32_t lo_q16, const si32_t hi_q16, si32_t* const result_q16);

/**
 * @brief Compute one trapezoidal-rule integration increment in Q16.
 *
 * Computes area = (prev + curr) * h / (2 * 65536) in Q16 arithmetic.
 *
 * @param[in]  prev_q16    Previous sample value in Q16.
 * @param[in]  curr_q16    Current sample value in Q16.
 * @param[in]  h_q16       Step size in Q16.
 * @param[out] result_q16  Pointer to store the trapezoid area in Q16.
 * @note Single area increment; caller must accumulate results across
 *       the integration interval.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_trapezoid_step_q16_f(const si32_t prev_q16, const si32_t curr_q16, const si32_t h_q16,
                                           si32_t* const result_q16);

/**
 * @brief Compute one Simpson-rule integration increment in Q16.
 *
 * Computes area = (f0 + 4*f1 + f2) * h / (3 * 65536) in Q16 arithmetic.
 *
 * @param[in]  f0_q16      First endpoint sample in Q16.
 * @param[in]  f1_q16      Midpoint sample in Q16.
 * @param[in]  f2_q16      Second endpoint sample in Q16.
 * @param[in]  h_q16       Step size in Q16.
 * @param[out] result_q16  Pointer to store Simpson area in Q16.
 * @note Single parabolic segment; caller must accumulate results across
 *       the integration interval.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_simpson_step_q16_f(const si32_t f0_q16, const si32_t f1_q16, const si32_t f2_q16,
                                         const si32_t h_q16, si32_t* const result_q16);

/**
 * @brief Evaluate a Chebyshev-series expansion in Q16.
 *
 * Evaluates using the Clenshaw recurrence: iterates from the highest to
 * the lowest coefficient maintaining two state variables d and dd, then
 * computes the final result as (x * d / 65536 - dd) + coeff[0].
 *
 * @param[in]  coeffs_q16  Chebyshev coefficients.
 * @param[in]  count       Number of coefficients.
 * @param[in]  x_q16       Evaluation point in Q16.
 * @param[out] result_q16  Pointer to store series value in Q16.
 * @note x_q16 shall map to [-65536, 65536] representing the Chebyshev
 *       domain [-1, 1].
 * @note Complexity: O(n) where n = count (Clenshaw recurrence).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, output parameters remain unchanged.
 * @req{NUM_001}
 */
si32_error_t si32_num_chebyshev_eval_q16_f(const si32_t* const coeffs_q16, const si32_t count, const si32_t x_q16,
                                           si32_t* const result_q16);

/**
 * @brief Test whether function values on an interval have opposite signs.
 *
 * Returns SI32_TRUE when fa and fb have different signs
 * (fa * fb < 0), indicating a root exists by the intermediate
 * value theorem.
 *
 * @param[in] f_lo Function value at the lower endpoint.
 * @param[in] f_hi Function value at the upper endpoint.
 * @return SI32_TRUE if f_lo and f_hi have opposite signs (root guaranteed by IVT);
 *         SI32_FALSE if same sign (root not guaranteed; double roots are not detected).
 * @req{NUM_001}
 */
SI32_ATTR_CONST si32_bool_t si32_num_root_sign_change_f(const si32_t f_lo, const si32_t f_hi);

/** @} */

#endif /* SI32_NUMERICS_H */
