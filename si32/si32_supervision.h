// SPDX-License-Identifier: Apache-2.0
// Copyright 2026 Martin Hovorka

/**
 * @file si32_supervision.h
 * @brief Runtime supervision: alive counters, sequence validation, and deadline monitoring.
 * @version 1.0.0
 * @date 2026-05-15
 *
 * Runtime supervision primitives for verifying correct program
 * execution order, liveness, and timing in safety-critical systems.
 * This header provides operations to:
 *
 *  - advance and validate monotonic alive counters;
 *  - validate expected sequence numbers against received values;
 *  - start and check task deadlines (timeout detection);
 *  - record program-flow checkpoints and compare against golden
 *    sequences;
 *  - step a logical supervision state machine (correct/incorrect
 *    transitions);
 *  - evaluate watchdog trigger conditions from supervision outcomes.
 *
 * Each function is stateless and single-step; the caller maintains
 * counters, timestamps, and checkpoint accumulators.  Supervision
 * failures are reported as error codes or boolean flags suitable for
 * driving watchdog or safe-state logic.
 *
 * Part of libsi32 -- see si32.h for the umbrella include.
 */

#ifndef SI32_SUPERVISION_H
#define SI32_SUPERVISION_H

#include "si32_types.h"

/* ========================================================================= */
/* clang-format off */
/** @defgroup supervision Watchdog, Freshness, and Data Supervision
 *  @brief Windowed watchdog, heartbeat, sequence-counter, stuck-signal, and
 *         glitch/debounce primitives for deterministic supervision logic.
 *
 *  All functions in this module are reentrant and free of shared state.
 *
 *  All functions execute in constant time (O(1)) with no data-dependent
 *  branches unless individually annotated with a different complexity.
 *  @see si32_watchdog.h
 *  @see si32_fault.h
 *  @see si32_fsm.h  Table-driven Finite State Machine (FSM) helpers for safety-critical systems.
 *  @see si32_power.h  Power management: battery SOC estimation, voltage scaling, and load balancing.
 *  @see si32_safestate.h  Safe-state enforcement, dwell-time monitoring, forbidden-state.
 *  @see si32_schedule.h  Task scheduling helpers: rate-monotonic slots, jitter measurement, and deadline checks.
 *  @see si32_time.h  Tick-based timing: elapsed time, periodic scheduling, phase accumulation, and timeout.
 *
 *  @par Failure Modes (FMEA Summary)
 *  | Failure Mode                     | Effect                        | Detection                                | Mitigation                     |
 *  |----------------------------------|-------------------------------|------------------------------------------|--------------------------------|
 *  | Watchdog serviced outside window | Temporal violation undetected | Window comparator check                  | Return SI32_FALSE              |
 *  | Stuck signal undetected          | Stale data propagated         | Stuck-signal detector (deadband + count) | Trip after threshold           |
 *  | Glitch passes filter             | Transient accepted as valid   | Tighter tolerance / longer stable count  | Tunable parameters             |
 *  | NULL pointer passed              | No supervision update         | NULL check at entry                      | Return SI32_ERROR_NULL_POINTER    |
 *  | Invalid argument (< 0)           | Computation skipped           | Range check at entry                     | Return SI32_ERROR_INVALID_ARGUMENT |
 *  | Division by zero                 | No ratio computed             | Zero expected check at entry             | Return SI32_ERROR_DIVIDE_BY_ZERO   |
 *  | Domain violation (lo > hi)       | Comparator output unpredictable | Threshold order check at entry         | Return SI32_ERROR_DOMAIN           |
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
 * @brief Test whether elapsed watchdog time lies within an allowed service window.
 *
 * Returns SI32_TRUE when min_ticks <= elapsed <= max_ticks.
 * @pre min_ticks <= max_ticks.
 *
 * @param[in] elapsed    Elapsed time since last service.
 * @param[in] min_ticks  Earliest allowed service time.
 * @param[in] max_ticks  Latest allowed service time.
 * @return SI32_TRUE if elapsed is inside the window, SI32_FALSE otherwise.
 * @req{SUP_001}
 */
SI32_ATTR_CONST si32_bool_t si32_sup_watchdog_window_ok_f(const si32_t elapsed, const si32_t min_ticks,
                                                          const si32_t max_ticks);

/**
 * @brief Test whether a watchdog trigger is due.
 *
 * Returns SI32_TRUE when elapsed >= max_ticks.
 *
 * @param[in] elapsed    Elapsed time since last service.
 * @param[in] max_ticks  Maximum allowed interval between services.
 * @return SI32_TRUE if service is due or overdue, SI32_FALSE otherwise.
 * @req{SUP_002}
 */
SI32_ATTR_CONST si32_bool_t si32_sup_watchdog_trigger_due_f(const si32_t elapsed, const si32_t max_ticks);

/**
 * @brief Test whether a heartbeat has been missed.
 *
 * Returns SI32_TRUE when (now - last_seen) > timeout.
 *
 * @param[in] now        Current timestamp.
 * @param[in] last_seen  Timestamp of the last heartbeat.
 * @param[in] timeout    Maximum allowed silence interval.
 * @return SI32_TRUE if the heartbeat is considered missed, SI32_FALSE otherwise.
 * @req{SUP_003}
 */
SI32_ATTR_CONST si32_bool_t si32_sup_heartbeat_missed_f(const si32_t now, const si32_t last_seen, const si32_t timeout);

/**
 * @brief Test whether a heartbeat interval falls inside an expected window.
 *
 * Returns SI32_TRUE when min_interval <= interval <= max_interval.
 * @pre min_interval <= max_interval.
 *
 * @param[in] interval      Measured heartbeat interval.
 * @param[in] min_interval  Minimum acceptable interval.
 * @param[in] max_interval  Maximum acceptable interval.
 * @return SI32_TRUE if interval is valid, SI32_FALSE otherwise.
 * @req{SUP_004}
 */
SI32_ATTR_CONST si32_bool_t si32_sup_heartbeat_window_ok_f(const si32_t interval, const si32_t min_interval,
                                                           const si32_t max_interval);

/**
 * @brief Advance a modular sequence counter by one step.
 *
 * Returns (counter + 1) % modulus.
 *
 * @param[in]  counter  Current sequence counter.
 * @param[in]  modulus  Counter modulus (must be > 0).
 * @param[out] result   Pointer to store the next counter value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SUP_005}
 */
si32_error_t si32_sup_sequence_counter_next_f(const si32_t counter, const si32_t modulus, si32_t* const result);

/**
 * @brief Compute forward modular delta between two sequence counters.
 *
 * Returns (current - previous + modulus) % modulus.
 *
 * @param[in]  previous  Previous sequence value.
 * @param[in]  current   Current sequence value.
 * @param[in]  modulus   Counter modulus (must be > 0).
 * @param[out] result    Pointer to store the forward delta.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SUP_006}
 */
si32_error_t si32_sup_sequence_counter_delta_f(const si32_t previous, const si32_t current, const si32_t modulus,
                                               si32_t* const result);

/**
 * @brief Test whether a sequence-counter transition is valid under a skip limit.
 *
 * Computes forward modular delta and returns SI32_TRUE when
 * 0 < delta <= max_skip.
 * @pre modulus > 0, max_skip >= 0.
 *
 * @param[in] previous  Previous sequence value.
 * @param[in] current   Current sequence value.
 * @param[in] modulus   Counter modulus.
 * @param[in] max_skip  Maximum allowed forward skip.
 * @return SI32_TRUE if the transition is valid, SI32_FALSE otherwise.
 * @req{SUP_007}
 */
SI32_ATTR_CONST si32_bool_t si32_sup_sequence_counter_valid_f(const si32_t previous, const si32_t current,
                                                              const si32_t modulus, const si32_t max_skip);

/**
 * @brief Test whether data has become stale relative to a timestamp.
 *
 * Returns SI32_TRUE when (now - sample_time) > max_age.
 *
 * @param[in] now         Current timestamp.
 * @param[in] sample_time Timestamp of the latest sample.
 * @param[in] max_age     Maximum acceptable age.
 * @return SI32_TRUE if the sample is stale, SI32_FALSE otherwise.
 * @req{SUP_008}
 */
SI32_ATTR_CONST si32_bool_t si32_sup_stale_data_f(const si32_t now, const si32_t sample_time, const si32_t max_age);

/**
 * @brief Update a stuck-signal detector using deadband and persistence threshold.
 *
 * If |current - previous| <= deadband, increments same_count; otherwise
 * resets it to 0. Sets result to SI32_TRUE when same_count >= threshold.
 *
 * @param[in]     previous    Previous sample.
 * @param[in]     current     Current sample.
 * @param[in]     deadband    Allowed difference still considered unchanged.
 * @param[in,out] same_count  Pointer to persistence counter.
 * @param[in]     threshold   Trip threshold for the persistence counter.
 * @param[out]    result      Pointer to store whether the signal is stuck.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SUP_009}
 */
si32_error_t si32_sup_stuck_signal_step_f(const si32_t previous, const si32_t current, const si32_t deadband,
                                          si32_t* const same_count, const si32_t threshold, si32_bool_t* const result);

/**
 * @brief Update a glitch filter with tolerance and stability counter.
 *
 * If |sample - accepted| > tolerance, resets stable_count to 0;
 * otherwise increments it. When stable_count reaches required_count,
 * updates accepted and signals a new emission.
 *
 * @param[in]     sample          New raw sample.
 * @param[in,out] accepted        Pointer to the accepted/stable sample.
 * @param[in]     tolerance       Allowed deviation while staying stable.
 * @param[in,out] stable_count    Pointer to stability counter.
 * @param[in]     required_count  Number of stable samples required.
 * @param[out]    result          Pointer to store whether a new accepted sample was emitted.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SUP_010}
 */
si32_error_t si32_sup_glitch_filter_step_f(const si32_t sample, si32_t* const accepted, const si32_t tolerance,
                                           si32_t* const stable_count, const si32_t required_count,
                                           si32_bool_t* const result);

/**
 * @brief Time-based debounce step with separate on/off persistence windows.
 *
 * Counts consecutive matching samples. Transitions to active when the
 * counter reaches on_ticks; transitions to inactive when it reaches
 * off_ticks.
 *
 * @param[in]     input_active  Raw input state.
 * @param[in]     on_ticks      Required consecutive active ticks before set.
 * @param[in]     off_ticks     Required consecutive inactive ticks before clear.
 * @param[in,out] counter       Pointer to debounce counter.
 * @param[in,out] state         Pointer to debounced state.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SUP_011}
 */
si32_error_t si32_sup_debounce_ticks_step_f(const si32_bool_t input_active, const si32_t on_ticks,
                                            const si32_t off_ticks, si32_t* const counter, si32_bool_t* const state);

/**
 * @brief Monoflop / one-shot timer step.
 *
 * On trigger, reloads counter to hold_ticks. Each step decrements
 * the counter; output is active while counter > 0.  A hold_ticks value
 * of zero is valid (monoflop fires and immediately expires).
 *
 * @param[in]     trigger     Whether the monoflop is triggered this step.
 * @param[in]     hold_ticks  Hold time after trigger (must be >= 0);
 *                            if hold_ticks < 0, returns SI32_ERROR_INVALID_ARGUMENT.
 * @param[in,out] counter     Pointer to hold counter.
 * @param[out]    output      Pointer to store output-active state.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT
 *         (hold_ticks < 0).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SUP_012}
 */
si32_error_t si32_sup_monoflop_step_f(const si32_bool_t trigger, const si32_t hold_ticks, si32_t* const counter,
                                      si32_bool_t* const output);

/**
 * @brief Update a trip counter with event and explicit clear control.
 *
 * On clear, resets counter to 0. On event, increments counter.
 * Sets result to SI32_TRUE when counter >= limit.
 *
 * @param[in,out] counter  Pointer to the current trip counter.
 * @param[in]     event    Whether a trip-causing event occurred.
 * @param[in]     clear    Whether to clear the counter.
 * @param[in]     limit    Threshold at or above which @p result becomes true.
 * @param[out]    result   Pointer to store the trip decision.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_INVALID_ARGUMENT.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SUP_013}
 */
si32_error_t si32_sup_trip_counter_step_f(si32_t* const counter, const si32_bool_t event, const si32_bool_t clear,
                                          const si32_t limit, si32_bool_t* const result);

/**
 * @brief Compute data-loss ratio in Q16 from received and expected counts.
 *
 * Computes the data loss ratio as Q16 fraction:
 * result = (expected - received) * 65536 / expected.
 * The result is clamped to [INT32_MIN, INT32_MAX].  When received > expected
 * (e.g., duplicate frames), the result is negative.
 *
 * @param[in]  received    Number of received samples/frames.
 * @param[in]  expected    Expected number of samples/frames.
 * @param[out] result_q16  Pointer to store the loss ratio in Q16
 *                         (negative when received > expected).
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DIVIDE_BY_ZERO.
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SUP_014}
 */
si32_error_t si32_sup_data_loss_ratio_q16_f(const si32_t received, const si32_t expected, si32_t* const result_q16);

/**
 * @brief Dual-threshold hysteresis comparator step.
 *
 * Implements a Schmitt-trigger style comparator:
 * - Output transitions to SI32_TRUE  when input rises above @p hi.
 * - Output transitions to SI32_FALSE when input falls below @p lo.
 * - Output holds its current state when input is between @p lo and @p hi.
 *
 * @param[in]  input   Raw signal value.
 * @param[in]  state   Current output state (SI32_TRUE = asserted).
 * @param[in]  lo      Low threshold (deassert below this; must be <= hi).
 * @param[in]  hi      High threshold (assert above this; must be >= lo).
 * @param[out] result  Pointer to store the updated output state.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, or SI32_ERROR_DOMAIN (lo > hi).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SUP_015}
 */
si32_error_t si32_sup_hysteresis_step_f(const si32_t input, const si32_bool_t state, const si32_t lo, const si32_t hi,
                                        si32_bool_t* const result);

/**
 * @brief Test whether a value lies within an inclusive [lo, hi] window.
 *
 * Returns SI32_TRUE if lo <= value <= hi (inclusive on both ends).
 * Used in monitoring functions to verify a signal remains within
 * a safe operating window (e.g. temperature, pressure, voltage).
 *
 * @param[in] value  Signal value to test.
 * @param[in] lo     Lower bound (inclusive).
 * @param[in] hi     Upper bound (inclusive, must be >= lo).
 * @return SI32_TRUE if lo <= value <= hi, SI32_FALSE otherwise.
 * @req{SUP_016}
 */
SI32_ATTR_CONST si32_bool_t si32_sup_window_comparator_f(const si32_t value, const si32_t lo, const si32_t hi);

/**
 * @brief Physical-model plausibility check -- reject a value that changed too fast.
 *
 * Returns SI32_TRUE if |curr - prev| <= @p max_change (physically plausible).
 * Returns SI32_FALSE if the change exceeds the maximum that a physical
 * process could produce in one step (e.g. sensor spike or communication error).
 *
 * @param[in] prev        Value at the previous time step.
 * @param[in] curr        Value at the current time step.
 * @param[in] max_change  Maximum physically possible change per step (must be >= 0).
 * @return SI32_TRUE if the change is plausible, SI32_FALSE if implausible.
 * @req{SUP_017}
 */
SI32_ATTR_CONST si32_bool_t si32_sup_rate_plausibility_f(const si32_t prev, const si32_t curr, const si32_t max_change);

/**
 * @brief Generalized N-Modular Redundancy majority vote with tolerance.
 *
 * Finds the first value in @p values that has a majority of peers (strictly
 * more than count/2) agreeing within @p tolerance and returns it as the
 * voted result.  Extends 2oo2/1oo2/2oo3 from si32_redundancy.h to
 * arbitrary N (up to the caller-managed array size).
 *
 * Returns SI32_ERROR_DOMAIN if no majority can be found.
 *
 * @param[in]  values     Array of redundant channel values (must not be NULL).
 * @param[in]  count      Number of channels (must be >= 2).
 * @param[in]  tolerance  Maximum difference for two values to be considered
 *                        in agreement (must be >= 0).
 *
 * @param[out] result     Pointer to store the majority-voted value.
 * @return SI32_SUCCESS, SI32_ERROR_NULL_POINTER, SI32_ERROR_DOMAIN (no majority),
 *         or SI32_ERROR_OUT_OF_RANGE (count < 2).
 * @post On success, output parameters contain a valid, deterministic result.
 * @post On any error return, the value of the output parameter(s) is unchanged.
 * @req{SUP_018}
 */
si32_error_t si32_sup_nmr_vote_f(const si32_t* const values, const si32_t count, const si32_t tolerance,
                                 si32_t* const result);

/** @} */

#endif /* SI32_SUPERVISION_H */
