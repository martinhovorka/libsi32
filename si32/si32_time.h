// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_time.h
 * @brief Tick-based timing: elapsed time, periodic scheduling, phase accumulation, and timeout.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Tick-based timing utilities for periodic scheduling, timeout
 * management, and wrap-safe timestamp arithmetic.  This header
 * provides operations to:
 *
 *  - compute elapsed ticks between two timestamps (wrap-safe);
 *  - test whether a periodic task is due for activation;
 *  - step a phase-accumulator (DDS) for precise frequency synthesis;
 *  - start and check simple timeouts;
 *  - advance a free-running tick counter;
 *  - convert between tick counts and milliseconds;
 *  - step a rate-divider (prescaler) counter;
 *  - compare timestamps with correct modular-wrap semantics;
 *  - compute the duration of an interval in ticks.
 *
 * All timing uses unsigned modular arithmetic internally to handle
 * counter wrapping without undefined behavior.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_TIME_H
#define SI32_TIME_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup time Wrap-Safe Time, Ticks, and Counters
 *  @brief Helpers for modular counter arithmetic, deadlines, and schedules.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_schedule.h
 *  @see si32_supervision.h
 *  @see si32_watchdog.h  Windowed watchdog service-window arithmetic and challenge-response helpers.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode               | Effect                                | Detection                           | Mitigation                                  |
 *  |----------------------------|---------------------------------------|-------------------------------------|---------------------------------------------|
 *  | Tick counter wrap-around   | Elapsed time appears negative or huge | Unsigned wrap-safe subtraction      | (now - start) always yields elapsed         |
 *  | Deadline set in the past   | Immediate or perpetual timeout        | Wrap-safe deadline comparison       | Treat (deadline - now) > half-range as past |
 *  | NULL pointer passed        | No time result computed               | NULL check at entry                 | Return SI32_ERROR_NULL_POINTER              |
 *  | Phase accumulator overflow | Periodic event skips a cycle          | Modular accumulator reset at period | Wrap naturally via unsigned modulus         |
 *  | Invalid period or modulus   | Division by zero at compute site      | Zero/negative period check at entry | Return SI32_ERROR_DOMAIN                    |
 *  | Division by zero            | No frequency computed                 | Zero period_ticks check at entry    | Return SI32_ERROR_DIVIDE_BY_ZERO            |
 *  | Arithmetic overflow         | Extended deadline wraps incorrectly   | 64-bit widening overflow check      | Return SI32_ERROR_OVERFLOW                  |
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
 * @brief Test whether tick left is strictly after tick right (modular comparison).
 *
 * Returns SI32_TRUE when (left - right) interpreted as unsigned
 * falls in the upper half of the 32-bit range.
 *
 * @param[in] left  First tick value.
 * @param[in] right Second tick value.
 * @return SI32_TRUE if left is after right in modular sense, SI32_FALSE otherwise.
 * @req{TIM_001}
 */
SI32_ATTR_CONST si32_bool_t si32_tim_tick_after_f(const si32_t left, const si32_t right);

/**
 * @brief Test whether tick left is strictly before tick right (modular comparison).
 *
 * Equivalent to tick_after(right, left).
 *
 * @param[in] left  First tick value.
 * @param[in] right Second tick value.
 * @return SI32_TRUE if left is before right in modular sense, SI32_FALSE otherwise.
 * @req{TIM_002}
 */
SI32_ATTR_CONST si32_bool_t si32_tim_tick_before_f(const si32_t left, const si32_t right);

/**
 * @brief Compute the elapsed ticks between start and end (wrap-safe).
 *
 * Returns (end - start) using unsigned subtraction to handle counter
 * wraps correctly.
 *
 * @param[in]  start  Start tick.
 * @param[in]  end    End tick.
 * @param[out] result Pointer to store the non-negative elapsed count.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_003}
 */
si32_error_t si32_tim_tick_elapsed_f(const si32_t start, const si32_t end, si32_t* const result);

/**
 * @brief Test whether a deadline has been reached (wrap-safe).
 *
 * Returns SI32_TRUE when now is at or past deadline using
 * unsigned modular comparison.
 *
 * @param[in] now      Current tick.
 * @param[in] deadline Target deadline tick.
 * @return SI32_TRUE if now is at or past deadline, SI32_FALSE otherwise.
 * @req{TIM_004}
 */
SI32_ATTR_CONST si32_bool_t si32_tim_deadline_reached_f(const si32_t now, const si32_t deadline);

/**
 * @brief Compute the next periodic event tick after now.
 *
 * Rounds now up to the next multiple of period.
 *
 * @param[in]  now    Current tick.
 * @param[in]  period Period in ticks (must be > 0).
 * @param[out] result Pointer to store the next event tick.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (period <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_005}
 */
si32_error_t si32_tim_periodic_next_f(const si32_t now, const si32_t period, si32_t* const result);

/**
 * @brief Align a tick value down to the nearest period boundary.
 *
 * Computes floor(tick / period) * period.
 *
 * @param[in]  tick   Tick value to align.
 * @param[in]  period Alignment period (must be > 0).
 * @param[out] result Pointer to store the aligned tick.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (period <= 0),
 *         or SI32_ERROR_OVERFLOW (floor result below INT32_MIN).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_006}
 */
si32_error_t si32_tim_align_period_floor_f(const si32_t tick, const si32_t period, si32_t* const result);

/**
 * @brief Align a tick value up to the nearest period boundary.
 *
 * Computes ceil(tick / period) * period.
 *
 * @param[in]  tick   Tick value to align.
 * @param[in]  period Alignment period (must be > 0).
 * @param[out] result Pointer to store the aligned tick.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (period <= 0), or SI32_ERROR_OVERFLOW (aligned tick exceeds INT32_MAX).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_007}
 */
si32_error_t si32_tim_align_period_ceil_f(const si32_t tick, const si32_t period, si32_t* const result);

/**
 * @brief Accumulate a phase with wrapping modulus (e.g., NCO, DDS).
 *
 * Advances the current phase by the given increment and reduces the result
 * modulo the specified modulus, keeping the phase within [0, modulus). This
 * is the core step for numerically controlled oscillators and direct digital
 * synthesis.
 *
 * @param[in]  phase     Current phase value.
 * @param[in]  increment Phase increment per step.
 * @param[in]  modulus   Phase wrapping modulus (must be > 0).
 * @param[out] result    Pointer to store the new phase (wrapped to [0, modulus)).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (modulus <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_008}
 */
si32_error_t si32_tim_phase_accumulate_f(const si32_t phase, const si32_t increment, const si32_t modulus,
                                         si32_t* const result);

/**
 * @brief Compute remaining ticks until a deadline (wrap-safe, clamped to >= 0).
 *
 * Returns max(deadline - now, 0), treating the computation as unsigned
 * difference to handle tick counter wraps correctly.
 *
 * @param[in]  now      Current tick.
 * @param[in]  deadline Target deadline tick.
 * @param[out] result   Pointer to store the remaining ticks (0 if past deadline).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_009}
 */
si32_error_t si32_tim_timer_remaining_f(const si32_t now, const si32_t deadline, si32_t* const result);

/**
 * @brief Validate that a monotonic interval [start, end] has span <= max_span.
 *
 * Returns SI32_TRUE when elapsed(start, end) <= max_span.
 *
 * @param[in] start    Start tick.
 * @param[in] end      End tick.
 * @param[in] max_span Maximum allowed span.
 * @return SI32_TRUE if elapsed(start, end) <= max_span, SI32_FALSE otherwise.
 * @req{TIM_010}
 */
SI32_ATTR_CONST si32_bool_t si32_tim_monotonic_interval_valid_f(const si32_t start, const si32_t end,
                                                                const si32_t max_span);

/**
 * @brief Compute signed modular distance from @p a to @p b.
 *
 * Returns (si32_t)((si32_u32_t)b - (si32_u32_t)a), treating the
 * difference as a signed wrap-safe distance.
 *
 * @param[in]  a       First tick value.
 * @param[in]  b       Second tick value.
 * @param[out] result  Pointer to store signed distance.
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_011}
 */
si32_error_t si32_tim_tick_distance_signed_f(const si32_t a, const si32_t b, si32_t* const result);

/**
 * @brief Test whether a modular tick value falls within a forward window.
 *
 * Returns SI32_TRUE when (value - start) as unsigned is less than width.
 *
 * @param[in] value  Tick value to test.
 * @param[in] start  Window start.
 * @param[in] width  Window width in ticks.
 * @return SI32_TRUE if value lies inside the window, SI32_FALSE otherwise.
 * @req{TIM_012}
 */
SI32_ATTR_CONST si32_bool_t si32_tim_tick_within_window_f(const si32_t value, const si32_t start, const si32_t width);

/**
 * @brief Test whether @p now lies inside an allowed deadline window.
 *
 * Returns SI32_TRUE when earliest <= now <= latest
 * using modular comparison.
 *
 * @param[in] now       Current time/tick.
 * @param[in] earliest  Earliest acceptable deadline.
 * @param[in] latest    Latest acceptable deadline.
 * @return SI32_TRUE if now is within [earliest, latest], SI32_FALSE otherwise.
 * @req{TIM_013}
 */
SI32_ATTR_CONST si32_bool_t si32_tim_deadline_window_ok_f(const si32_t now, const si32_t earliest, const si32_t latest);

/**
 * @brief Compute current phase within a period.
 *
 * Returns now mod period (adjusted for negative now to stay in [0, period)).
 *
 * @param[in]  now      Current tick/time.
 * @param[in]  period   Period modulus (must be > 0).
 * @param[out] result   Pointer to store phase in [0, period).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_014}
 */
si32_error_t si32_tim_period_phase_f(const si32_t now, const si32_t period, si32_t* const result);

/**
 * @brief Extend a timeout/deadline by a positive amount.
 *
 * Returns deadline + extension via 64-bit widening. Overflow is
 * checked.
 *
 * @param[in]  deadline   Current deadline.
 * @param[in]  extension  Additional time.
 * @param[out] result     Pointer to store extended deadline.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_OVERFLOW.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_015}
 */
si32_error_t si32_tim_timeout_extend_f(const si32_t deadline, const si32_t extension, si32_t* const result);

/**
 * @brief Shrink a timeout/deadline by a positive amount.
 *
 * Returns deadline - reduction using wrapping unsigned subtraction.
 *
 * @param[in]  deadline   Current deadline.
 * @param[in]  reduction  Amount to subtract.
 * @param[out] result     Pointer to store shrunken deadline.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_016}
 */
si32_error_t si32_tim_timeout_shrink_f(const si32_t deadline, const si32_t reduction, si32_t* const result);

/**
 * @brief Compute a frequency in Q16 Hz from a period measured in ticks.
 *
 * Returns @p tick_freq_hz / @p period_ticks in Q16 fixed-point.  Useful for
 * converting a captured capture-compare period register value into a Q16
 * frequency without floating-point arithmetic.
 *
 * @param[in]  tick_freq_hz  Tick clock frequency in Hz (must be > 0).
 * @param[in]  period_ticks  Measured period in ticks (must be > 0; zero returns DIVIDE_BY_ZERO, negative returns DOMAIN).
 * @param[out] result_q16    Pointer to store the frequency in Q16 Hz.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DIVIDE_BY_ZERO (period_ticks == 0),
 *         SI32_ERROR_DOMAIN (period_ticks < 0 or tick_freq_hz <= 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_017}
 */
si32_error_t si32_tim_rate_hz_q16_f(const si32_t tick_freq_hz, const si32_t period_ticks, si32_t* const result_q16);

/**
 * @brief Decompose an elapsed tick count into wall-clock fields.
 *
 * Converts @p total_ms milliseconds into integer days, hours, minutes,
 * seconds, and residual milliseconds.  All output pointers are required.
 *
 * @param[in]  total_ms   Total elapsed time in milliseconds (must be >= 0).
 * @param[out] days       Days component (required).
 * @param[out] hours      Hours component 0-23 (required).
 * @param[out] minutes    Minutes component 0-59 (required).
 * @param[out] seconds    Seconds component 0-59 (required).
 * @param[out] millis     Milliseconds component 0-999 (required).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_018}
 */
si32_error_t si32_tim_format_ms_f(const si32_t total_ms, si32_t* const days, si32_t* const hours, si32_t* const minutes,
                                  si32_t* const seconds, si32_t* const millis);

/**
 * @brief Test whether a tick falls within a jitter-bounded arrival window.
 *
 * Given an expected arrival tick @p expected, a negative jitter bound
 * @p early_jitter (<= 0), and a positive jitter bound @p late_jitter (>= 0),
 * returns SI32_TRUE if @p actual_tick is within
 * [@p expected + @p early_jitter, @p expected + @p late_jitter].
 * All arithmetic is wrap-safe using si32_tim_tick_distance_signed_f semantics.
 *
 * @param[in] actual_tick   Tick that was actually observed.
 * @param[in] expected      Nominal expected tick.
 * @param[in] early_jitter  Maximum allowed early arrival (negative or zero).
 * @param[in] late_jitter   Maximum allowed late arrival (positive or zero).
 * @return SI32_TRUE if within the jitter window, SI32_FALSE otherwise.
 * @req{TIM_019}
 */
SI32_ATTR_CONST si32_bool_t si32_tim_jitter_window_ok_f(const si32_t actual_tick, const si32_t expected,
                                                        const si32_t early_jitter, const si32_t late_jitter);

/**
 * @brief Compute the wrap-safe elapsed time since a reference timestamp.
 *
 * Computes (now - reference) using signed 64-bit widening.  If the raw
 * delta is below INT32_MIN (indicating a 32-bit counter wrap), one wrap
 * period (2^32) is added to recover the true forward elapsed time before
 * clamping.  The result is clamped to [INT32_MIN, INT32_MAX] and written
 * to @p result.  Always succeeds (given a non-NULL output pointer).
 *
 * @param[in]  now        Current tick counter (wraps freely as unsigned 32-bit).
 * @param[in]  reference  Reference tick from which elapsed time is measured.
 * @param[out] result     Pointer to store elapsed ticks, clamped to [INT32_MIN, INT32_MAX].
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_020}
 */
si32_error_t si32_tim_elapsed_since_f(const si32_t now, const si32_t reference, si32_t* const result);

/**
 * @brief Compute the next periodic tick aligned to a grid offset.
 *
 * Returns the smallest tick value @p t > @p now such that
 * (@p t - @p phase) mod @p period == 0.
 *
 * Useful for synchronizing multiple periodic tasks to a shared timebase with
 * individual phase offsets, without per-task state beyond the last execution
 * tick.
 *
 * @param[in]  now     Current tick.
 * @param[in]  period  Task period in ticks (must be > 0).
 * @param[in]  phase   Phase offset in ticks (must be >= 0 and < period).
 * @param[out] result  Pointer to store the next aligned deadline.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{TIM_021}
 */
si32_error_t si32_tim_next_aligned_f(const si32_t now, const si32_t period, const si32_t phase, si32_t* const result);

/** @} */

#endif /* SI32_TIME_H */
