// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_watchdog.h
 * @brief Windowed watchdog service-window arithmetic and challenge-response helpers.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Windowed watchdogs require the software to service them neither too early
 * nor too late -- both early service and missed service are treated as faults.
 * This header provides the integer arithmetic needed to:
 *  - compute the valid service window [open_tick, close_tick] from a period
 *    and a configurable window fraction;
 *  - test whether a proposed service tick falls inside that window;
 *  - compute hardware prescaler values for a given clock and timeout;
 *  - generate and verify a simple challenge-response token (LFSR-based, no
 *    cryptographic security guarantee -- for watchdog personalization only);
 *  - detect double-service and missed-service conditions.
 *
 * All functions are pure, reentrant, and free of dynamic allocation.
 * None access hardware registers directly; that is the caller's responsibility.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_WATCHDOG_H
#define SI32_WATCHDOG_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup watchdog Windowed Watchdog Arithmetic and Challenge-Response
 *  @brief Service-window computation, double/missed-service detection, and
 *         prescaler calculation for hardware watchdog timers.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_supervision.h
 *  @see si32_time.h
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                | Effect                            | Detection                        | Mitigation                     |
 *  |-----------------------------|-----------------------------------|----------------------------------|--------------------------------|
 *  | Watchdog not serviced       | Timeout triggers reset/safe-state | Timeout detection                | System-level recovery          |
 *  | Watchdog serviced too early | Window violation undetected       | Window check returns SI32_FALSE  | Caller acts on result          |
 *  | Counter wrap                | Elapsed time incorrect            | Unsigned arithmetic handles wrap | Document wrap semantics        |
 *  | NULL pointer passed         | No result written                 | NULL check at entry              | Return SI32_ERROR_NULL_POINTER |
 *  | Invalid parameter value (non-positive period, fraction, or timeout) | Incorrect window or prescaler computed | Parameter range check at entry | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | Computed reload value exceeds hardware maximum | Hardware register overflow on write | Reload vs. max_reload comparison | Return SI32_ERROR_OUT_OF_RANGE |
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
 * @brief Compute the tick at which the watchdog service window opens.
 *
 * window_open = last_service + period * (65536 - open_fraction_q16) / 65536
 *
 * The window occupies the final @p open_fraction_q16 / 65536 portion of the
 * period.  A larger open_fraction means the window opens earlier.
 *
 * @param[in]  last_service      Tick at which the watchdog was last serviced.
 * @param[in]  period            Watchdog period in ticks (must be > 0).
 * @param[in]  open_fraction_q16 Fraction of the period that is the open window,
 *                               in Q16 (0 = never opens; 32768 = last 50%).
 *                               Must be in [0, 65536).
 * @param[out] result            Pointer to store the window-open tick.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{WDG_001}
 */
si32_error_t si32_wdg_window_open_f(const si32_t last_service, const si32_t period, const si32_t open_fraction_q16,
                                    si32_t* const result);

/**
 * @brief Compute the tick at which the watchdog service window closes.
 *
 * window_close = last_service + period
 *
 * @param[in]  last_service  Tick at which the watchdog was last serviced.
 * @param[in]  period        Watchdog period in ticks (must be > 0).
 * @param[out] result        Pointer to store the window-close tick.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{WDG_002}
 */
si32_error_t si32_wdg_window_close_f(const si32_t last_service, const si32_t period, si32_t* const result);

/**
 * @brief Test whether a proposed service tick is inside the valid window.
 *
 * Returns SI32_TRUE if window_open <= now < window_close using
 * signed comparison.
 *
 * @param[in] now           Current tick value.
 * @param[in] window_open   Window-open tick (from si32_wdg_window_open_f).
 * @param[in] window_close  Window-close tick (from si32_wdg_window_close_f).
 * @return SI32_TRUE if the service would be accepted, SI32_FALSE otherwise.
 * @req{WDG_003}
 */
SI32_ATTR_CONST si32_bool_t si32_wdg_in_window_f(const si32_t now, const si32_t window_open, const si32_t window_close);

/**
 * @brief Detect a double-service attempt (serviced too early after the last service).
 *
 * Returns SI32_TRUE if (now - last_service) < min_interval, indicating
 * that the watchdog was serviced again before the window opened.
 * Double-service is a safety violation in some standards (e.g. Autosar).
 *
 * @param[in] now          Current tick value.
 * @param[in] last_service Tick of the last accepted service.
 * @param[in] min_interval Minimum ticks between services (must be >= 0).
 * @return SI32_TRUE if a double-service violation is detected, SI32_FALSE otherwise.
 * @req{WDG_004}
 */
SI32_ATTR_CONST si32_bool_t si32_wdg_double_service_f(const si32_t now, const si32_t last_service,
                                                      const si32_t min_interval);

/**
 * @brief Detect a missed-service condition (window has already closed).
 *
 * Returns SI32_TRUE if now >= window_close, i.e.
 * the service window has passed without a valid service.
 *
 * @param[in] now           Current tick value.
 * @param[in] window_close  Window-close tick.
 * @return SI32_TRUE if the window has closed without a service, SI32_FALSE otherwise.
 * @req{WDG_005}
 */
SI32_ATTR_CONST si32_bool_t si32_wdg_missed_service_f(const si32_t now, const si32_t window_close);

/**
 * @brief Compute a hardware watchdog prescaler for a desired timeout.
 *
 * Finds the smallest integer prescaler P >= 1 such that the watchdog
 * timer value does not exceed @p max_reload when configured to time out
 * after @p timeout_ticks at a clock rate of @p clock_hz:
 *
 *   reload = timeout_ticks / P  (must fit in [1, max_reload])
 *
 * @param[in]  timeout_ticks  Desired timeout expressed in clock ticks (must be > 0).
 * @param[in]  clock_hz       Watchdog input clock in Hz (must be > 0;
 *                            validated but not used in the tick-based
 *                            prescaler calculation -- reserved for future use).
 * @param[in]  max_reload     Maximum hardware reload value (e.g. 0xFFF for 12-bit;
 *                            must be > 0).
 * @param[out] prescaler      Pointer to store the computed prescaler value.
 * @param[out] reload         Pointer to store the corresponding reload value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_OUT_OF_RANGE,
 *         SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{WDG_006}
 */
si32_error_t si32_wdg_prescaler_f(const si32_t timeout_ticks, const si32_t clock_hz, const si32_t max_reload,
                                  si32_t* const prescaler, si32_t* const reload);

/**
 * @brief Generate a watchdog challenge-response token from seed and counter.
 *
 * Computes a simple personalization token used by external watchdog ICs that
 * require the host to send a correct response to a hardware challenge.
 *
 * Token = seed XOR rotate_left(counter, 7) XOR 0xA5A5A5A5 -- deterministic,
 * no secrets.  This is NOT a cryptographic MAC; use si32_cryptography.h
 * for that.
 *
 * @param[in]  seed     System-unique seed (e.g. from OTP/NVM).
 * @param[in]  counter  Rolling counter value (e.g. from the watchdog IC).
 * @param[out] result   Pointer to store the 32-bit response token.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{WDG_007}
 */
si32_error_t si32_wdg_token_f(const si32_t seed, const si32_t counter, si32_t* const result);

/**
 * @brief Verify a received challenge-response token.
 *
 * Computes the expected token and compares it against @p received.
 *
 * @param[in] seed      System-unique seed.
 * @param[in] counter   Rolling counter value.
 * @param[in] received  Token received from the watchdog IC or remote node.
 * @return SI32_TRUE if the token matches, SI32_FALSE otherwise.
 * @req{WDG_008}
 */
SI32_ATTR_CONST si32_bool_t si32_wdg_token_ok_f(const si32_t seed, const si32_t counter, const si32_t received);

/**
 * @brief Count consecutive missed watchdog services and trip at threshold.
 *
 * Increments @p miss_count each time this function is called with
 * @p serviced == SI32_FALSE, resets to 0 on a valid service.  Sets
 * @p tripped when the count reaches @p max_misses.
 *
 * @param[in]     serviced   SI32_TRUE if the watchdog was serviced this period.
 * @param[in,out] miss_count Pointer to the consecutive miss counter.
 * @param[in]     max_misses Trip threshold (must be > 0).
 * @param[out]    tripped    Pointer to store SI32_TRUE when the threshold is reached.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{WDG_009}
 */
si32_error_t si32_wdg_miss_step_f(const si32_bool_t serviced, si32_t* const miss_count, const si32_t max_misses,
                                  si32_bool_t* const tripped);

/**
 * @brief Compute the remaining margin in ticks before the watchdog deadline expires.
 *
 * Returns @p deadline - @p now.  A negative result means the deadline has already
 * been exceeded.  Useful for pre-empting a watchdog service kick before timeout.
 *
 * @param[in]  now       Current tick counter value.
 * @param[in]  deadline  Absolute tick value at which the watchdog expires.
 * @param[out] result    Pointer to store the signed margin (can be negative).
 * @return SI32_SUCCESS or SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{WDG_010}
 */
si32_error_t si32_wdg_expiry_margin_f(const si32_t now, const si32_t deadline, si32_t* const result);

/**
 * @brief Test whether the kick-period jitter lies within an allowed tolerance.
 *
 * Checks |@p actual_period - @p nominal_period| <= @p tolerance.
 * A functional-safety watchdog requires the servicing period to remain
 * within a bounded jitter envelope to detect CPU lockstep divergence.
 *
 * @param[in] actual_period   Measured period between the last two kicks (ticks).
 * @param[in] nominal_period  Expected nominal kick period (ticks, must be > 0).
 * @param[in] tolerance       Maximum allowed absolute deviation (ticks, must be >= 0).
 * @return SI32_TRUE if jitter is within tolerance, SI32_FALSE otherwise.
 * @req{WDG_011}
 */
SI32_ATTR_CONST si32_bool_t si32_wdg_jitter_ok_f(const si32_t actual_period, const si32_t nominal_period,
                                                 const si32_t tolerance);

/**
 * @brief Validate a post-reset cause register against an expected cause set.
 *
 * Checks that every set bit in @p cause_mask is also set in @p expected_causes
 * (i.e. @p cause_mask is a subset of @p expected_causes).  An unexpected reset
 * cause indicates that a watchdog-triggered reset was the result of an
 * uncontrolled fault rather than an intentional test.
 *
 * @param[in] cause_mask       Bitmask read from the MCU reset-cause register.
 * @param[in] expected_causes  Bitmask of causes that are acceptable after a reset.
 * @return SI32_TRUE if all bits in cause_mask are covered by expected_causes, SI32_FALSE otherwise.
 * @req{WDG_012}
 */
SI32_ATTR_CONST si32_bool_t si32_wdg_reset_cause_valid_f(const si32_t cause_mask, const si32_t expected_causes);

/**
 * @brief Count consecutive serviced watchdog windows and trip if below a threshold.
 *
 * Increments @p *count when @p serviced is SI32_TRUE, resets to zero otherwise.
 * Sets @p *tripped to SI32_TRUE when the cumulative count reaches @p threshold,
 * indicating the watchdog has been serviced reliably for the required run length.
 *
 * @param[in,out] count      Running count of consecutive serviced windows.
 * @param[in]     serviced   SI32_TRUE if the current window was serviced.
 * @param[in]     threshold  Count required to confirm healthy operation (must be > 0).
 * @param[out]    tripped    Set to SI32_TRUE when count reaches threshold.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{WDG_013}
 */
si32_error_t si32_wdg_service_count_step_f(si32_t* const count, const si32_bool_t serviced, const si32_t threshold,
                                           si32_bool_t* const tripped);

/**
 * @brief Compute a capped exponential reset-escalation timeout.
 *
 * Returns min(@p base_timeout << @p reset_count, @p max_timeout).
 * Used to implement exponential back-off between successive watchdog-triggered
 * resets, preventing rapid reset cycling under persistent hard faults.
 *
 * @param[in]  reset_count   Number of consecutive resets observed (must be >= 0); if reset_count < 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[in]  base_timeout  Base timeout value in ticks; if base_timeout <= 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[in]  max_timeout   Maximum allowed timeout; if max_timeout < base_timeout, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[out] result        Pointer to store the computed timeout.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_INVALID_ARGUMENT (reset_count < 0, base_timeout <= 0, or max_timeout < base_timeout).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{WDG_014}
 */
si32_error_t si32_wdg_recovery_timeout_f(const si32_t reset_count, const si32_t base_timeout, const si32_t max_timeout,
                                         si32_t* const result);

/** @} */

#endif /* SI32_WATCHDOG_H */
