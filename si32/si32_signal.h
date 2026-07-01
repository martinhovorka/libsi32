// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_signal.h
 * @brief Integer signal processing: FIR, IIR, CORDIC, DFT, and decimation.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Integer digital signal processing building blocks for filtering,
 * spectral analysis, and waveform characterization.  This header
 * provides operations to:
 *
 *  - step FIR filters (multiply-accumulate with coefficient arrays);
 *  - step IIR biquad filters (direct form II transposed);
 *  - perform CORDIC rotation steps for sin/cos and atan2;
 *  - compute radix-2 DFT butterfly operations;
 *  - decimate signal streams by integer factors;
 *  - maintain simple and exponential moving averages;
 *  - compute the median of three values;
 *  - detect signal peaks and zero crossings;
 *  - accumulate RMS energy estimates;
 *  - step an envelope follower (attack/release);
 *  - step an automatic gain control loop;
 *  - apply a first-order DC-blocking high-pass filter.
 *
 * All filters operate one sample at a time; the caller manages delay
 * lines and filter state buffers.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_SIGNAL_H
#define SI32_SIGNAL_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup signal Signal Processing
 *  @brief Filtering, detection, transforms, waveform generation, and measurement.
 *         All continuous-domain values are represented as Q16 fixed-point unless
 *         otherwise noted.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_control.h
 *  @see si32_fixed.h
 *  @see si32_kalman.h  Scalar Kalman filter primitives in Q16 fixed-point arithmetic.
 *  @see si32_slew.h  Slew-rate limiting: symmetric and asymmetric rate clamping with Q16 sub-step support.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                            | Effect                  | Detection                                  | Mitigation                         |
 *  |-----------------------------------------|-------------------------|--------------------------------------------|------------------------------------|
 *  | Filter coefficient overflow in multiply | Incorrect filter output | 64-bit intermediate accumulator            | Return SI32_ERROR_OVERFLOW         |
 *  | Unstable IIR pole placement             | Output diverges         | Coefficient stability guaranteed by caller | Document pole-magnitude constraint |
 *  | NULL pointer passed                     | No filter step computed | NULL check at entry                        | Return SI32_ERROR_NULL_POINTER     |
 *  | Decimation factor zero                  | Division by zero        | Factor > 0 check at entry                  | Return SI32_ERROR_DIVIDE_BY_ZERO   |
 *  | Iteration/index/bit-width out of range  | Rejected computation    | Range check at function entry              | Return SI32_ERROR_OUT_OF_RANGE     |
 *  | Window length or count zero             | Division by zero domain | Domain check at function entry             | Return SI32_ERROR_DOMAIN           |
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

/* --- Filtering ----------------------------------------------------------- */

/**
 * @brief Biquad IIR filter direct-form-II step (all coefficients in Q16).
 *
 * Implements one step of a second-order IIR biquad using
 * direct-form-II transposed structure with 64-bit intermediate
 * products (each divided by 65536). The caller maintains delay
 * elements w1 and w2 across calls.
 *
 * @param[in]     x      Input sample.
 * @param[in]     b0     Feed-forward coefficient b0 (Q16).
 * @param[in]     b1     Feed-forward coefficient b1 (Q16).
 * @param[in]     b2     Feed-forward coefficient b2 (Q16).
 * @param[in]     a1     Feedback coefficient a1 (Q16).
 * @param[in]     a2     Feedback coefficient a2 (Q16).
 * @param[in,out] w1     Pointer to first delay element (updated in place).
 * @param[in,out] w2     Pointer to second delay element (updated in place).
 * @param[out]    y      Pointer to store the output sample.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_001}
 */
si32_error_t si32_sig_biquad_step_q16_f(const si32_t x, const si32_t b0, const si32_t b1, const si32_t b2,
                                        const si32_t a1, const si32_t a2, si32_t* const w1, si32_t* const w2,
                                        si32_t* const y);

/**
 * @brief Single FIR tap accumulate: acc += (coeff * sample) >> 16 (Q16).
 *
 * Widens coeff and sample to 64-bit, multiplies, right-shifts by 16
 * to maintain Q16 scaling, and adds to the accumulator.
 *
 * @param[in] acc    Current accumulator value.
 * @param[in] coeff  FIR coefficient (Q16).
 * @param[in] sample Input sample.
 * @return Updated accumulator.
 * @req{SIG_002}
 */
SI32_ATTR_CONST si32_t si32_sig_fir_tap_q16_f(const si32_t acc, const si32_t coeff, const si32_t sample);

/**
 * @brief Exponential moving average step: out = alpha*x + (1-alpha)*prev.
 *
 * Computes one EMA update step: prev + alpha * (x - prev), using Q16
 * fixed-point arithmetic with 64-bit intermediates.
 *
 * @param[in] prev      Previous output.
 * @param[in] x         New input sample.
 * @param[in] alpha_q16 Smoothing factor in Q16 (0 = no update, 65536 = instant).
 * @return Updated output.
 * @req{SIG_003}
 */
SI32_ATTR_CONST si32_t si32_sig_ema_step_q16_f(const si32_t prev, const si32_t x, const si32_t alpha_q16);

/**
 * @brief Moving-sum sliding-window step: subtract outgoing sample, add incoming.
 *
 * Computes sum + add - remove using 64-bit intermediates.
 *
 * @param[in]  sum     Current running sum.
 * @param[in]  add     New sample entering the window.
 * @param[in]  remove  Old sample leaving the window.
 * @param[out] result  Pointer to store the updated sum.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_004}
 */
si32_error_t si32_sig_moving_sum_step_f(const si32_t sum, const si32_t add, const si32_t remove, si32_t* const result);

/**
 * @brief Leaky peak-hold step: hold peak or decay toward zero.
 *
 * If |sample| exceeds the current peak, returns |sample|; otherwise
 * decays the peak by subtracting decay_q16, clamped to zero.
 *
 * @param[in] peak       Current peak value (>= 0).
 * @param[in] sample     New input sample (absolute value used).
 * @param[in] decay_q16  Subtractive decay amount subtracted per step when no new peak.
 * @return Updated peak value (clamped to 0 minimum).
 * @req{SIG_005}
 */
SI32_ATTR_CONST si32_t si32_sig_peak_hold_step_f(const si32_t peak, const si32_t sample, const si32_t decay_q16);

/* --- Detection ----------------------------------------------------------- */

/**
 * @brief Zero-crossing detector: returns SI32_TRUE if the sign of a and b differ.
 *
 * Detects whether the signal has crossed through zero between two consecutive
 * samples by testing for a sign change. Useful for frequency measurement and
 * edge detection in sampled signals.
 *
 * @param[in] a Previous sample.
 * @param[in] b Current sample.
 * @return SI32_TRUE if a crossing occurred, SI32_FALSE otherwise.
 * @req{SIG_006}
 */
SI32_ATTR_CONST si32_bool_t si32_sig_zero_crossing_f(const si32_t a, const si32_t b);

/**
 * @brief Zero-crossing count step: increment count when a crossing is detected.
 *
 * Increments the running crossing count by one whenever a sign change is
 * detected between the previous and current sample. Designed for
 * sample-by-sample streaming accumulation.
 *
 * @param[in] count Current crossing count.
 * @param[in] prev  Previous sample.
 * @param[in] curr  Current sample.
 * @return Updated crossing count.
 * @req{SIG_007}
 */
SI32_ATTR_CONST si32_t si32_sig_zc_count_step_f(const si32_t count, const si32_t prev, const si32_t curr);

/**
 * @brief Schmitt trigger (hysteretic comparator): update binary state.
 *
 * Returns 1 when value >= threshold_high, 0 when value <= threshold_low,
 * and preserves the current state in the hysteresis band.
 *
 * @param[in] state           Current output state (0 or 1).
 * @param[in] value           Input value.
 * @param[in] threshold_low   Lower threshold; output switches to 0 when value falls below.
 * @param[in] threshold_high  Upper threshold; output switches to 1 when value rises above.
 * @return New output state (0 or 1).
 * @req{SIG_008}
 */
SI32_ATTR_CONST si32_t si32_sig_schmitt_trigger_f(const si32_t state, const si32_t value, const si32_t threshold_low,
                                                  const si32_t threshold_high);

/* --- Transforms ---------------------------------------------------------- */

/**
 * @brief CORDIC vectoring/rotation single iteration step (Q16).
 *
 * Performs one CORDIC rotation iteration, rotating the vector (x, y)
 * by the angle step indexed by iteration i.
 *
 * @param[in]  x   X component input.
 * @param[in]  y   Y component input.
 * @param[in]  z   Angle accumulator input.
 * @param[in]  i   Iteration index (0..15).
 * @param[out] xo  Pointer to store updated X.
 * @param[out] yo  Pointer to store updated Y.
 * @param[out] zo  Pointer to store updated angle accumulator.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (i > 15).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_009}
 */
si32_error_t si32_sig_cordic_rotate_step_f(const si32_t x, const si32_t y, const si32_t z, const si32_t i,
                                           si32_t* const xo, si32_t* const yo, si32_t* const zo);

/**
 * @brief Goertzel algorithm state update step (Q16 integer).
 *
 * Computes s[n] = x + coeff_q16 * s[n-1] / 65536 - s[n-2].
 *
 * @param[in]  s_prev2   State s[n-2].
 * @param[in]  s_prev1   State s[n-1].
 * @param[in]  x         Input sample.
 * @param[in]  coeff_q16 2*cos(2*pi*k/N) in Q16.
 * @param[out] s_next    Pointer to store s[n].
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_010}
 */
si32_error_t si32_sig_goertzel_step_f(const si32_t s_prev2, const si32_t s_prev1, const si32_t x,
                                      const si32_t coeff_q16, si32_t* const s_next);

/**
 * @brief Goertzel final magnitude squared from the last two state values (Q16).
 *
 * Computes the squared magnitude output of a Goertzel filter given
 * the two delay-line states and the Q16 coefficient.
 *
 * @param[in]  s1        State s[N-1].
 * @param[in]  s2        State s[N-2].
 * @param[in]  coeff_q16 2*cos(2*pi*k/N) in Q16.
 * @param[out] mag_sq    Pointer to store magnitude squared (Q16).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_011}
 */
si32_error_t si32_sig_goertzel_mag_sq_q16_f(const si32_t s1, const si32_t s2, const si32_t coeff_q16,
                                            si32_t* const mag_sq);

/**
 * @brief DIF FFT butterfly: (ar+j*ai, br+j*bi) * twiddle (wr+j*wi), Q16.
 *
 * Computes twiddle product tr = (br*wr - bi*wi)/65536, ti = (bi*wr + br*wi)/65536,
 * then outputs (ar+tr, ai+ti) and (ar-tr, ai-ti).
 *
 * @param[in]  ar  Real part of A input.
 * @param[in]  ai  Imaginary part of A input.
 * @param[in]  br  Real part of B input.
 * @param[in]  bi  Imaginary part of B input.
 * @param[in]  wr  Real part of twiddle factor (Q16).
 * @param[in]  wi  Imaginary part of twiddle factor (Q16).
 * @param[out] or_ Pointer to store real part of butterfly output A.
 * @param[out] oi  Pointer to store imaginary part of butterfly output A.
 * @param[out] pr  Pointer to store real part of butterfly output B.
 * @param[out] pi  Pointer to store imaginary part of butterfly output B.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_012}
 */
si32_error_t si32_sig_fft_butterfly_q16_f(const si32_t ar, const si32_t ai, const si32_t br, const si32_t bi,
                                          const si32_t wr, const si32_t wi, si32_t* const or_, si32_t* const oi,
                                          si32_t* const pr, si32_t* const pi);

/**
 * @brief Bit-reversal permutation index for an N = 2^log2n point transform.
 *
 * Reverses the lowest log2n bits of i to produce the permuted index.
 *
 * @param[in]  i      Input index; if i < 0 or i >= (1 << log2n), returns SI32_ERROR_OUT_OF_RANGE.
 * @param[in]  log2n  log2 of transform size; if log2n < 1 or log2n > 30, returns SI32_ERROR_OUT_OF_RANGE.
 * @param[out] result Pointer to store the bit-reversed index.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OUT_OF_RANGE (i out of [0, 2^log2n-1] or log2n out of [1, 30]).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_013}
 */
si32_error_t si32_sig_bit_rev_index_f(const si32_t i, const si32_t log2n, si32_t* const result);

/**
 * @brief Walsh-Hadamard transform butterfly step: computes (a+b, a-b).
 *
 * Adds and subtracts via 64-bit intermediates; stores p = a + b, q = a - b.
 *
 * @param[in]  a  First input.
 * @param[in]  b  Second input.
 * @param[out] p  Pointer to store a + b.
 * @param[out] q  Pointer to store a - b.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_014}
 */
si32_error_t si32_sig_wht_butterfly_f(const si32_t a, const si32_t b, si32_t* const p, si32_t* const q);

/* --- Generation ---------------------------------------------------------- */

/**
 * @brief NCO/DDS phase accumulator step: phase += freq_word (wraps modulo 2^32).
 *
 * Adds the frequency tuning word to the phase accumulator using
 * unsigned wrapping arithmetic.
 *
 * @param[in] phase     Current phase accumulator value.
 * @param[in] freq_word Frequency tuning word.
 * @return Updated phase accumulator.
 * @req{SIG_015}
 */
SI32_ATTR_CONST si32_t si32_sig_nco_step_f(const si32_t phase, const si32_t freq_word);

/**
 * @brief Sine approximation from an 8-entry Q16 LUT indexed by bits [5:7] of phase.
 *
 * Extracts bits [5:7] of the phase word and uses them to index into
 * a static 8-entry look-up table of Q16-scaled sine values.
 *
 * @param[in] phase Phase value; bits [5:7] select from an 8-entry LUT.
 * @return Sine value in Q16 (range [-65536, 65536]).
 * @req{SIG_016}
 */
SI32_ATTR_CONST si32_t si32_sig_sin_lut8_f(const si32_t phase);

/**
 * @brief Cosine approximation from an 8-entry Q16 LUT indexed by bits [5:7] of phase.
 *
 * Adds a quarter-period offset (64) to the phase and delegates to
 * the sine LUT, exploiting cos(x) = sin(x + pi/2).
 *
 * @param[in] phase Phase value; bits [5:7] select from an 8-entry LUT.
 * @return Cosine value in Q16 (range [-65536, 65536]).
 * @req{SIG_017}
 */
SI32_ATTR_CONST si32_t si32_sig_cos_lut8_f(const si32_t phase);

/**
 * @brief Integer atan2 approximation (Q16 result scaled so 2^16 = 2pi radians).
 *
 * Linear approximation: r = |y| * 65536 / (|x| + |y|), adjusted for quadrant.
 * Returns 0 when both x and y are zero.
 *
 * @param[in]  y      Y component.
 * @param[in]  x      X component.
 * @param[out] result Pointer to store the angle in Q16 units.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_018}
 */
si32_error_t si32_sig_atan2_q16_f(const si32_t y, const si32_t x, si32_t* const result);

/* --- Measurement --------------------------------------------------------- */

/**
 * @brief RMS accumulator step: result = acc + sample * sample (overflow checked).
 *
 * Adds sample^2 to the running accumulator via 64-bit intermediate.
 * Returns SI32_ERROR_OVERFLOW if the sum exceeds INT32_MAX.
 *
 * @param[in]  acc    Running sum of squares.
 * @param[in]  sample Input sample.
 * @param[out] result Pointer to store the updated sum of squares.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_019}
 */
si32_error_t si32_sig_rms_accumulate_f(const si32_t acc, const si32_t sample, si32_t* const result);

/**
 * @brief DTMF row/column tone detect: classify row (0-3) and column (0-3) from bin energies.
 *
 * Maps positive bin energy to an index via modulo 4; returns -1 for
 * non-positive energy.
 *
 * @param[in]  row_bin_energy  Maximum energy among row frequency bins.
 * @param[in]  col_bin_energy  Maximum energy among column frequency bins.
 * @param[out] row             Pointer to store the detected row index (0-3).
 * @param[out] col             Pointer to store the detected column index (0-3).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_020}
 */
si32_error_t si32_sig_dtmf_decode_f(const si32_t row_bin_energy, const si32_t col_bin_energy, si32_t* const row,
                                    si32_t* const col);

/**
 * @brief 3-sample running median filter.
 *
 * Selects the middle value of three samples via conditional
 * comparisons, rejecting impulse noise.
 *
 * @param[in] a First sample.
 * @param[in] b Second sample (center).
 * @param[in] c Third sample.
 * @return Median of a, b, and c.
 * @req{SIG_021}
 */
SI32_ATTR_CONST si32_t si32_sig_median_filter3_f(const si32_t a, const si32_t b, const si32_t c);

/**
 * @brief DC blocking filter step in Q16: y[n] = x[n] - x[n-1] + alpha * y[n-1].
 *
 * Computes input - prev_in + alpha_q16 * prev_out / 65536.
 *
 * @param[in]  prev_in   Previous input sample.
 * @param[in]  prev_out  Previous output sample.
 * @param[in]  input     Current input sample.
 * @param[in]  alpha_q16 Filter coefficient in Q16 (close to 65536 for slow DC removal).
 * @param[out] result    Pointer to store the output sample.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_022}
 */
si32_error_t si32_sig_dc_block_step_q16_f(const si32_t prev_in, const si32_t prev_out, const si32_t input,
                                          const si32_t alpha_q16, si32_t* const result);

/**
 * @brief Automatic gain control step in Q16.
 *
 * Adjusts gain to bring the signal envelope toward a target level.
 * Increases or decreases gain by a fixed step each call.
 *
 * @param[in]  signal      Current input signal.
 * @param[in]  gain_q16    Current gain in Q16.
 * @param[in]  target_q16  Target signal level in Q16.
 * @param[in]  attack_q16  Attack/decay rate in Q16.
 * @param[out] result      Pointer to store the updated gain value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_023}
 */
si32_error_t si32_sig_agc_step_q16_f(const si32_t signal, const si32_t gain_q16, const si32_t target_q16,
                                     const si32_t attack_q16, si32_t* const result);

/**
 * @brief Asymmetric slew rate limiter with different rise and fall limits.
 *
 * Computes (input - prev) and clamps the difference to
 * [-max_fall, +max_rise], then adds the clamped delta to prev.
 *
 * @param[in] prev     Previous output value.
 * @param[in] input    Target input value.
 * @param[in] max_rise Maximum positive change per step.
 * @param[in] max_fall Maximum negative change per step (positive value).
 * @return Rate-limited output.
 * @req{SIG_024}
 */
SI32_ATTR_CONST si32_t si32_sig_slew_rate_limit_f(const si32_t prev, const si32_t input, const si32_t max_rise,
                                                  const si32_t max_fall);

/**
 * @brief Second-order resonator (Goertzel variant) step for tone generation/detection.
 *
 * Computes next_s0 = x + coeff_q16 * s0 / 65536 - s1, and sets next_s1 = s0.
 *
 * @param[in]  s0        First state variable.
 * @param[in]  s1        Second state variable.
 * @param[in]  coeff_q16 Resonator coefficient in Q16 (2 * cos(2pif/fs)).
 * @param[in]  x         Input sample.
 * @param[out] next_s0   Pointer to store updated first state.
 * @param[out] next_s1   Pointer to store updated second state.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_025}
 */
si32_error_t si32_sig_resonator_step_q16_f(const si32_t s0, const si32_t s1, const si32_t coeff_q16, const si32_t x,
                                           si32_t* const next_s0, si32_t* const next_s1);

/**
 * @brief Hann window coefficient at index i of n in Q16.
 *
 * Computes w(i) = 32768 - 32768 * (n - 2*i) / n (integer approximation).
 *
 * @param[in]  i      Window index (0 to n-1).
 * @param[in]  n      Window length.
 * @param[out] result Pointer to store the coefficient in Q16.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_026}
 */
si32_error_t si32_sig_window_hann_q16_f(const si32_t i, const si32_t n, si32_t* const result);

/**
 * @brief Hamming window coefficient at index i of n in Q16.
 *
 * Computes w(i) = 35389 - 30147 * (n - 2*i) / n (integer approximation).
 *
 * @param[in]  i      Window index (0 to n-1).
 * @param[in]  n      Window length.
 * @param[out] result Pointer to store the coefficient in Q16.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_027}
 */
si32_error_t si32_sig_window_hamming_q16_f(const si32_t i, const si32_t n, si32_t* const result);

/**
 * @brief Crest factor squared: peak^2 / rms^2 (avoids square root).
 *
 * Returns peak^2 / rms_sq via 64-bit intermediate division.
 * Returns -1 when rms_sq <= 0.
 *
 * @param[in] peak   Peak value.
 * @param[in] rms_sq RMS squared value (must not be 0).
 * @return Crest factor squared, or -1 if rms_sq <= 0.
 * @req{SIG_028}
 */
SI32_ATTR_CONST si32_t si32_sig_crest_factor_sq_f(const si32_t peak, const si32_t rms_sq);

/**
 * @brief Signal energy accumulation step: acc + sample^2 (L2 squared energy).
 *
 * Widens to 64-bit, computes acc + sample * sample. Returns
 * SI32_ERROR_OVERFLOW if the result exceeds INT32_MAX.
 *
 * @param[in]  acc    Current accumulator.
 * @param[in]  sample New sample.
 * @param[out] result Pointer to store the updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_029}
 */
si32_error_t si32_sig_energy_accumulate_f(const si32_t acc, const si32_t sample, si32_t* const result);

/**
 * @brief Cross-correlation accumulation step: acc + left * right.
 *
 * Accumulates one product term of a cross-correlation computation. Call this
 * function once per lag-shifted sample pair to build the full correlation
 * result incrementally.
 *
 * @param[in]  acc     Current accumulator.
 * @param[in]  left    Left sample.
 * @param[in]  right   Right sample.
 * @param[out] result  Pointer to store updated accumulator.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_030}
 */
si32_error_t si32_sig_corr_step_f(const si32_t acc, const si32_t left, const si32_t right, si32_t* const result);

/**
 * @brief Linearly resample between two samples using a Q16 fraction.
 *
 * Computes prev + frac_q16 * (next - prev) / 65536.
 *
 * @param[in]  prev      Previous sample.
 * @param[in]  next      Next sample.
 * @param[in]  frac_q16  Fractional position in Q16.
 * @param[out] result    Pointer to store interpolated sample.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_031}
 */
si32_error_t si32_sig_resample_linear_step_f(const si32_t prev, const si32_t next, const si32_t frac_q16,
                                             si32_t* const result);

/**
 * @brief Phase-locked-loop update step in Q16.
 *
 * Computes proportional = kp * error / 65536, accumulates integral
 * += ki * error / 65536, sets freq = proportional + integral, then
 * advances phase += freq.
 *
 * @param[in]     phase_error_q16  Current phase error.
 * @param[in]     kp_q16           Proportional gain.
 * @param[in]     ki_q16           Integral gain.
 * @param[in,out] integrator_q16   Pointer to integrator state.
 * @param[in,out] freq_q16         Pointer to frequency-control word.
 * @param[in,out] phase_q16        Pointer to phase accumulator.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_032}
 */
si32_error_t si32_sig_pll_step_q16_f(const si32_t phase_error_q16, const si32_t kp_q16, const si32_t ki_q16,
                                     si32_t* const integrator_q16, si32_t* const freq_q16, si32_t* const phase_q16);

/**
 * @brief Compute I/Q magnitude squared.
 *
 * Widens to 64-bit, computes i*i + q*q. Returns SI32_ERROR_OVERFLOW
 * if the result exceeds INT32_MAX.
 *
 * @param[in]  i       In-phase component.
 * @param[in]  q       Quadrature component.
 * @param[out] result  Pointer to store i*i + q*q.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_033}
 */
si32_error_t si32_sig_iq_magnitude_sq_f(const si32_t i, const si32_t q, si32_t* const result);

/**
 * @brief Compute I/Q phase in Q16 angular units.
 *
 * Delegates to si32_sig_atan2_q16_f(q, i).
 *
 * @param[in]  i       In-phase component.
 * @param[in]  q       Quadrature component.
 * @param[out] result  Pointer to store phase angle in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_034}
 */
si32_error_t si32_sig_iq_phase_q16_f(const si32_t i, const si32_t q, si32_t* const result);

/**
 * @brief Blackman window coefficient at index @p i of length @p n in Q16.
 *
 * Integer approximation: w(i) = 27526 - 32768*(n-2i)/n + 5243*(n-4*(i mod half))/n.
 *
 * @param[in]  i      Window index.
 * @param[in]  n      Window length.
 * @param[out] result Pointer to store coefficient in Q16.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_035}
 */
si32_error_t si32_sig_window_blackman_q16_f(const si32_t i, const si32_t n, si32_t* const result);

/**
 * @brief Update a DC estimator in Q16 using exponential smoothing.
 *
 * Tracks the DC (mean) component of a signal using an exponential
 * moving average with time constant controlled by alpha.
 *
 * @param[in]  dc_q16      Previous DC estimate.
 * @param[in]  sample_q16  New sample.
 * @param[in]  alpha_q16   Smoothing factor in Q16.
 * @param[out] result_q16  Pointer to store updated estimate.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_036}
 */
si32_error_t si32_sig_dc_estimator_step_q16_f(const si32_t dc_q16, const si32_t sample_q16, const si32_t alpha_q16,
                                              si32_t* const result_q16);

/**
 * @brief Finalize RMS from accumulated sum-of-squares and sample count.
 *
 * Computes sqrt(sum_sq / count) using integer Newton's method.
 *
 * @param[in]  sum_sq      Sum of squared samples.
 * @param[in]  count       Number of accumulated samples.
 * @param[out] result_q16  Pointer to store RMS in Q16.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @note Complexity: O(n) where n is the input count/size.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_037}
 */
si32_error_t si32_sig_rms_finalize_q16_f(const si32_t sum_sq, const si32_t count, si32_t* const result_q16);

/**
 * @brief Digital notch (band-reject) filter step -- second-order IIR.
 *
 * Eliminates a specific frequency from a signal (e.g. mains hum at 50/60 Hz,
 * mechanical resonance).  State variables @p s1 and @p s2 carry the internal
 * filter memory between calls and must be initialised to 0.
 *
 * Transfer function: H(z) = (1 - 2*cos(omega)*z^-^1 + z^-^2) /
 *                            (1 - r*2*cos(omega)*z^-^1 + r^2*z^-^2)
 *
 * Both the cos coefficient and the radius are supplied pre-scaled as Q16 values.
 * Set @p r_q16 slightly below 65536 (e.g. 64881 ~= 0.99) to obtain a narrow notch.
 *
 * @param[in]     x_q16       Input sample in Q16.
 * @param[in,out] s1_q16      First filter state variable in Q16.
 * @param[in,out] s2_q16      Second filter state variable in Q16.
 * @param[in]     cos_q16     cos(2pi*f_notch/f_s) in Q16.
 * @param[in]     r_q16       Pole radius in Q16 (0 < r < 65536; typical: 64881).
 * @param[out]    result_q16  Pointer to store the filtered output sample in Q16.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_038}
 */
si32_error_t si32_sig_notch_step_q16_f(const si32_t x_q16, si32_t* const s1_q16, si32_t* const s2_q16,
                                       const si32_t cos_q16, const si32_t r_q16, si32_t* const result_q16);

/**
 * @brief Optimal 5-sample median using a 9-comparison sorting network.
 *
 * Returns the median of exactly five samples without dynamic allocation,
 * branching on data ordering, or iteration.  Suitable for spike rejection in
 * sensor readings where latency must be bounded and deterministic.
 *
 * @param[in] a  First  sample.
 * @param[in] b  Second sample.
 * @param[in] c  Third  sample.
 * @param[in] d  Fourth sample.
 * @param[in] e  Fifth  sample.
 * @return The median value of the five inputs.
 * @req{SIG_039}
 */
SI32_ATTR_CONST si32_t si32_sig_median5_f(si32_t a, si32_t b, si32_t c, si32_t d, si32_t e);

/**
 * @brief Welford online variance step -- numerically stable single-pass update.
 *
 * Maintains a running mean and the second-order M_2 moment required to
 * compute the variance from a stream of samples.  Welford's algorithm is
 * preferred over the naive sum-of-squares method because it avoids
 * catastrophic cancellation when mean and sample values are large.
 *
 * After N calls, variance = result_m2 / N (population) or / (N-1) (sample).
 *
 * @param[in]  count       Sample count including the current sample (must be >= 1).
 * @param[in]  prev_mean   Running mean before this sample.
 * @param[in]  sample      New sample value.
 * @param[out] new_mean    Pointer to store the updated running mean.
 * @param[out] new_m2      Pointer to store the updated M_2 accumulator.
 * @param[in]  prev_m2     M_2 accumulator before this sample.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (count < 1).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_040}
 */
si32_error_t si32_sig_variance_welford_step_f(const si32_t count, const si32_t prev_mean, const si32_t prev_m2,
                                              const si32_t sample, si32_t* const new_mean, si32_t* const new_m2);

/**
 * @brief Dithered quantization -- add triangular dither before rounding.
 *
 * Quantizes @p value to the nearest multiple of (1 << @p bits) after
 * adding a triangular-PDF dither value.  Dithering breaks up the limit
 * cycles and idle tones that plain truncation/rounding introduces in
 * low-signal-level situations (audio, sigma-delta converters).
 *
 * The dither is computed deterministically from @p dither_state (which
 * acts as a simple LFSR seed) to avoid requiring an external RNG.
 *
 * @param[in]     value         Input sample to quantize.
 * @param[in,out] dither_state  Pointer to the dither LFSR state (initial: any non-zero).
 * @param[in]     bits          Number of bits to discard (1-30; must be > 0).
 * @param[out]    result        Pointer to store the dithered quantized output.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_041}
 */
si32_error_t si32_sig_quantize_dither_f(const si32_t value, si32_t* const dither_state, const si32_t bits,
                                        si32_t* const result);

/**
 * @brief Detect a signal envelope -- absolute peak with exponential decay.
 *
 * Maintains a peak-hold envelope that follows the absolute value of the
 * input instantaneously on attack and decays exponentially on release.
 * Useful for vibration monitoring, knock detection, and over-amplitude
 * supervision.
 *
 *   envelope = max(|input|, envelope - decay_q16 * envelope / 65536)
 *
 * @param[in]     input        Current input sample.
 * @param[in,out] envelope     Pointer to the running envelope state (must be >= 0).
 * @param[in]     decay_q16    Decay factor per step in Q16 (0 < decay < 65536).
 * @param[out]    result       Pointer to store the updated envelope value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @pre All output pointer parameters shall not be SI32_NULL_PTR (checked at runtime — violation returns SI32_ERROR_NULL_POINTER).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On error, all output pointer parameters remain unchanged.
 * @req{SIG_042}
 */
si32_error_t si32_sig_envelope_step_q16_f(const si32_t input, si32_t* const envelope, const si32_t decay_q16,
                                          si32_t* const result);

/** @} */

#endif /* SI32_SIGNAL_H */
